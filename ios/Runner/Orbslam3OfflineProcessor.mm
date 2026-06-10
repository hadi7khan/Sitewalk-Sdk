#import "Orbslam3OfflineProcessor.h"

#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>
#import <ImageIO/ImageIO.h>
#import <UIKit/UIKit.h>

#if __has_include(<INSCoreMedia/INSCoreMedia.h>)
#import <INSCoreMedia/INSCoreMedia.h>
#endif

#include <float.h>
#include <math.h>

#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
#import "../Orbslam3/include/sitewalk_orbslam3_ios.hpp"
#include <opencv2/imgproc.hpp>
#endif

static NSString * const SitewalkOrbslam3ErrorDomain = @"com.example.sitewalk.orbslam3";
static const int SitewalkOrbslam3InputWidth = 1280;
static const int SitewalkOrbslam3InputHeight = 720;
// Dual-fisheye 360° video: each lens is cropped to a square and resized to this size.
// Single-lens fisheye: the full square frame is resized directly to this size.
static const int SitewalkOrbslam3FisheyeInputSize = 640;
// Dual-fisheye 360°: two lenses side by side → 2:1 aspect ratio.
static const double SitewalkDualFisheyeAspectThreshold = 1.9;
// Single-lens fisheye: square (or near-square) frame from Insta360 single-lens mode.
// Must be large enough to distinguish from regular square social-media videos.
static const double SitewalkSingleFisheyeMinLongSide = 2500.0;
static const double SitewalkImageExtractionIntervalSeconds = 4.0;
// Monocular ORB-SLAM scale is arbitrary. In current iPhone/Insta360 captures,
// 0.45 SLAM units gives roughly the backend target density of ~45 images/min.
static const double SitewalkImageExtractionDistance = 0.45;
static const CGFloat SitewalkExtractedImageJpegQuality = 0.86;
static const int SitewalkExtractedPanoImageWidth = 4096;
static const int SitewalkExtractedPanoImageHeight = 2048;
static const NSUInteger SitewalkMinimumJpegByteCount = 4096;
static const int SitewalkStitchedVideoBitrate = 40 * 1024 * 1024;
// The INSCoreMedia offscreen stitched extractor is disabled because it can
// crash on-device while processing downloaded dual-track X5 video.
static const BOOL SitewalkEnableExperimentalOffscreenExtraction = NO;

// Vocabulary is 139 MB and takes several minutes to load from text.
// We keep one MonocularSession alive for the lifetime of the processor so
// the vocabulary is only loaded on the first call; subsequent videos just
// call reset() to clear the map and reuse the same in-memory vocabulary.
@interface Orbslam3OfflineProcessor () {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  std::unique_ptr<sitewalk_orbslam3_ios::MonocularSession> _cachedSession;
  NSString *_cachedVocabularyPath;
  NSString *_cachedSettingsPath;
#endif
}
@end

#if __has_include(<INSCoreMedia/INSCoreMedia.h>)
@interface SitewalkExportSimplifyDelegate : NSObject <INSRExporter2ManagerDelegate>
@property(nonatomic, strong) dispatch_semaphore_t semaphore;
@property(nonatomic, strong, nullable) NSError *error;
@property(nonatomic) INSExporter2State state;
@property(nonatomic) float progress;
@property(nonatomic) BOOL finished;
@end

@implementation SitewalkExportSimplifyDelegate
- (instancetype)init {
  self = [super init];
  if (self != nil) {
    _semaphore = dispatch_semaphore_create(0);
    _state = INSExporter2StateInterrupt;
    _progress = 0;
    _finished = NO;
  }
  return self;
}

- (void)exporter2Manager:(INSExporter2Manager *)manager progress:(float)progress {
  self.progress = progress;
}

- (void)exporter2Manager:(INSExporter2Manager *)manager state:(INSExporter2State)state error:(NSError *)error {
  self.state = state;
  self.error = error;
  self.finished = YES;
  dispatch_semaphore_signal(self.semaphore);
}

- (void)exporter2Manager:(INSExporter2Manager *)manager
           correctOffset:(NSString *)correctOffset
                errorNum:(int)errorNum
                totalNum:(int)totalNum
               clipIndex:(int)clipIndex
                    type:(NSString *)type {
}
@end
#endif

@implementation Orbslam3OfflineProcessor

- (void)dealloc {
  [self shutdown];
}

- (void)shutdown {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  if (_cachedSession) {
    _cachedSession->shutdown();
    _cachedSession.reset();
  }
  _cachedVocabularyPath = nil;
  _cachedSettingsPath = nil;
#endif
}

- (void)preloadVocabularyAsync:(nullable void(^)(BOOL ready, NSError *_Nullable error))completion {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  NSString *vocabPath    = [self.class resolveResourcePath:nil filename:@"ORBvoc"             extension:@"txt"];
  NSString *settingsPath = [self.class resolveResourcePath:nil filename:@"insta360_x5_fisheye" extension:@"yaml"];

  if (!vocabPath || ![[NSFileManager defaultManager] fileExistsAtPath:vocabPath] ||
      !settingsPath || ![[NSFileManager defaultManager] fileExistsAtPath:settingsPath]) {
    if (completion) {
      completion(NO, [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                         code:6
                                     userInfo:@{NSLocalizedDescriptionKey:
                                       @"ORBvoc.txt or insta360_x5_fisheye.yaml not found in bundle"}]);
    }
    return;
  }

  // Reuse if paths already match — vocabulary is already in memory.
  if (_cachedSession && _cachedSession->is_open() &&
      [_cachedVocabularyPath isEqualToString:vocabPath] &&
      [_cachedSettingsPath   isEqualToString:settingsPath]) {
    if (completion) completion(YES, nil);
    return;
  }

  NSString *localVocab    = vocabPath;
  NSString *localSettings = settingsPath;

  // ORBvoc.txt loads consume several minutes on a 512 KB GCD stack.
  // Use an NSThread with 8 MB stack to match the offline processing path.
  NSThread *thread = [[NSThread alloc] initWithBlock:^{
    sitewalk_orbslam3_ios::RunOptions options;
    options.vocabularyPath = localVocab.UTF8String ?: "";
    options.settingsPath   = localSettings.UTF8String ?: "";
    options.fps = 10.0;

    auto session = std::make_unique<sitewalk_orbslam3_ios::MonocularSession>(options);
    if (!session->is_open()) {
      NSString *msg = [NSString stringWithUTF8String:session->error_message().c_str()];
      if (completion) {
        completion(NO, [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                           code:9
                                       userInfo:@{NSLocalizedDescriptionKey: msg ?: @"Failed to open ORB-SLAM3 session"}]);
      }
      return;
    }

    _cachedSession         = std::move(session);
    _cachedVocabularyPath  = localVocab;
    _cachedSettingsPath    = localSettings;

    if (completion) completion(YES, nil);
  }];
  thread.stackSize        = 8 * 1024 * 1024;
  thread.qualityOfService = NSQualityOfServiceUtility;
  [thread start];
#else
  if (completion) {
    completion(NO, [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                       code:4
                                   userInfo:@{NSLocalizedDescriptionKey: [self.class backendStatus]}]);
  }
#endif
}

- (void)resetForNewCapture {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  if (_cachedSession && _cachedSession->is_open()) {
    _cachedSession->reset();
  }
#endif
}

- (BOOL)trackFrameData:(const unsigned char *)data
                 width:(int)width
                height:(int)height
                stride:(int)stride
             timestamp:(NSTimeInterval)timestamp
                    tx:(nullable double *)tx
                    ty:(nullable double *)ty
                    tz:(nullable double *)tz
                    qx:(nullable double *)qx
                    qy:(nullable double *)qy
                    qz:(nullable double *)qz
                    qw:(nullable double *)qw {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  if (!_cachedSession || !_cachedSession->is_open()) return NO;
  sitewalk_orbslam3_ios::PoseSample pose;
  bool tracked = _cachedSession->track_monochrome_frame(
      data, width, height, stride, timestamp, &pose);
  if (tracked) {
    if (tx) *tx = pose.tx; if (ty) *ty = pose.ty; if (tz) *tz = pose.tz;
    if (qx) *qx = pose.qx; if (qy) *qy = pose.qy; if (qz) *qz = pose.qz; if (qw) *qw = pose.qw;
  }
  return tracked ? YES : NO;
#else
  return NO;
#endif
}

+ (BOOL)isBackendAvailable {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  return sitewalk_orbslam3_ios::backend_available() ? YES : NO;
#else
  return NO;
#endif
}

+ (NSString *)backendStatus {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  return [NSString stringWithUTF8String:sitewalk_orbslam3_ios::backend_status().c_str()];
#else
  return @"ORB-SLAM3 iOS backend is not linked. Build ios/Orbslam3 for iphoneos/iphonesimulator, link libsitewalk_orbslam3_ios.a plus OpenCV/Eigen/DBoW2/g2o/Sophus, and define SITEWALK_ORBSLAM3_AVAILABLE.";
#endif
}

- (nullable NSDictionary *)processVideoAtPath:(NSString *)videoPath
                                    captureId:(NSString *)captureId
                                     settings:(nullable NSString *)settingsPath
                                   vocabulary:(nullable NSString *)vocabularyPath
                                          fps:(double)fps
                                     progress:(nullable void(^)(NSString *status))progress
                                        error:(NSError **)error {
  NSFileManager *fileManager = NSFileManager.defaultManager;
  if (![fileManager fileExistsAtPath:videoPath]) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:1
                               userInfo:@{NSLocalizedDescriptionKey: [NSString stringWithFormat:@"Video file not found: %@", videoPath]}];
    }
    return nil;
  }

  NSURL *videoURL = [NSURL fileURLWithPath:videoPath];
  AVURLAsset *asset = [AVURLAsset URLAssetWithURL:videoURL options:nil];
  if (asset.tracks.count == 0) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:2
                               userInfo:@{NSLocalizedDescriptionKey: [NSString stringWithFormat:@"Video file has no readable tracks: %@", videoPath]}];
    }
    return nil;
  }

#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
  if (!sitewalk_orbslam3_ios::backend_available()) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:3
                               userInfo:@{NSLocalizedDescriptionKey: self.class.backendStatus}];
    }
    return nil;
  }

  // Auto-detect dual-fisheye 360° video and pick the matching YAML.
  // An explicit settingsPath always overrides detection.
  // Use MAX/MIN of width and height so we catch both landscape (5760×2880)
  // and portrait (2880×5760) storage orientations — both have a 2:1 long/short ratio.
  NSString *defaultSettingsFilename = @"insta360_perspective_monocular";
  if (settingsPath == nil || settingsPath.length == 0) {
    AVAssetTrack *detectionTrack = [asset tracksWithMediaType:AVMediaTypeVideo].firstObject;
    if (detectionTrack != nil) {
      CGSize sz = detectionTrack.naturalSize;
      CGFloat longSide  = MAX(sz.width, sz.height);
      CGFloat shortSide = MIN(sz.width, sz.height);
      CGFloat ratio = shortSide > 0 ? longSide / shortSide : 0;
      if (ratio > SitewalkDualFisheyeAspectThreshold) {
        // Dual-fisheye 360°: two lenses side by side (5760×2880, etc.)
        defaultSettingsFilename = @"insta360_x5_fisheye";
      } else if (ratio < 1.2 && longSide >= SitewalkSingleFisheyeMinLongSide) {
        // Single fisheye lens: square/near-square format (e.g. 3840×3840 from Insta360 single-lens mode)
        defaultSettingsFilename = @"insta360_x5_fisheye";
      }
    }
  }
  NSString *resolvedSettingsPath = [self.class resolveResourcePath:settingsPath
                                                          filename:defaultSettingsFilename
                                                         extension:@"yaml"];
  NSString *resolvedVocabularyPath = [self.class resolveResourcePath:vocabularyPath
                                                            filename:@"ORBvoc"
                                                           extension:@"txt"];

  if (resolvedSettingsPath == nil || ![fileManager fileExistsAtPath:resolvedSettingsPath]) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:5
                               userInfo:@{NSLocalizedDescriptionKey: @"ORB-SLAM3 settings YAML was not found. Pass settingsPath or bundle insta360_perspective_monocular.yaml."}];
    }
    return nil;
  }

  if (resolvedVocabularyPath == nil || ![fileManager fileExistsAtPath:resolvedVocabularyPath]) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:6
                               userInfo:@{NSLocalizedDescriptionKey: @"ORB-SLAM3 vocabulary was not found. Pass vocabularyPath or bundle ORBvoc.txt."}];
    }
    return nil;
  }

  NSError *readerError = nil;
  NSDictionary *readerPayload = [self runOrbslamOnAsset:asset
                                              videoPath:videoPath
                                             captureId:captureId
                                               settings:resolvedSettingsPath
                                             vocabulary:resolvedVocabularyPath
                                                    fps:fps
                                             progress:progress
                                                  error:&readerError];
  if (readerPayload == nil) {
    if (error != nil) {
      *error = readerError ?: [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                                  code:7
                                              userInfo:@{NSLocalizedDescriptionKey: @"ORB-SLAM3 iOS processing failed without a native error."}];
    }
    return nil;
  }
  return readerPayload;
#else
  if (error != nil) {
    NSMutableDictionary *details = [@{
      NSLocalizedDescriptionKey: self.class.backendStatus,
      @"videoPath": videoPath,
      @"captureId": captureId,
      @"frameFps": @(fps)
    } mutableCopy];
    if (settingsPath != nil) {
      details[@"settingsPath"] = settingsPath;
    }
    if (vocabularyPath != nil) {
      details[@"vocabularyPath"] = vocabularyPath;
    }
    *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain code:4 userInfo:details];
  }
  return nil;
#endif
}

#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
+ (nullable NSString *)resolveResourcePath:(nullable NSString *)explicitPath
                                  filename:(NSString *)filename
                                 extension:(NSString *)extension {
  if (explicitPath != nil && explicitPath.length > 0) {
    return explicitPath;
  }
  NSString *path = [NSBundle.mainBundle pathForResource:filename ofType:extension];
  if (path != nil) {
    return path;
  }
  return nil;
}

- (nullable NSDictionary *)runOrbslamOnAsset:(AVURLAsset *)asset
                                   videoPath:(NSString *)videoPath
                                  captureId:(NSString *)captureId
                                    settings:(NSString *)settingsPath
                                  vocabulary:(NSString *)vocabularyPath
                                         fps:(double)fps
                                    progress:(nullable void(^)(NSString *status))progress
                                       error:(NSError **)error {
  NSArray<AVAssetTrack *> *videoTracks = [asset tracksWithMediaType:AVMediaTypeVideo];
  AVAssetTrack *videoTrack = videoTracks.firstObject;
  if (videoTrack == nil) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:8
                               userInfo:@{NSLocalizedDescriptionKey: @"Video file has no video track"}];
    }
    return nil;
  }

  // Detect fisheye video format. Two cases:
  //  1. Dual-fisheye 360°: 2:1 aspect ratio (e.g. 5760×2880). Crop one lens → 640×640.
  //  2. Single-lens fisheye: square/near-square, large dimensions (e.g. 3840×3840).
  //     Resize the full frame → 640×640. Same KB8 YAML as dual-fisheye.
  const CGSize videoNaturalSize = videoTrack.naturalSize;
  const CGFloat _longSide  = MAX(videoNaturalSize.width, videoNaturalSize.height);
  const CGFloat _shortSide = MIN(videoNaturalSize.width, videoNaturalSize.height);
  const CGFloat _aspectRatio = _shortSide > 0 ? _longSide / _shortSide : 0;
  const BOOL isDualFisheyeVideo    = _aspectRatio > SitewalkDualFisheyeAspectThreshold;
  const BOOL isSingleFisheyeVideo  = !isDualFisheyeVideo && _aspectRatio < 1.2
                                      && _longSide >= SitewalkSingleFisheyeMinLongSide;
  const BOOL isFisheyeVideo        = isDualFisheyeVideo || isSingleFisheyeVideo;
  const int targetWidth  = isFisheyeVideo ? SitewalkOrbslam3FisheyeInputSize : SitewalkOrbslam3InputWidth;
  const int targetHeight = isFisheyeVideo ? SitewalkOrbslam3FisheyeInputSize : SitewalkOrbslam3InputHeight;

  // AVAssetReader delivers raw pixel buffers WITHOUT applying preferredTransform.
  // Derive the rotation we must apply ourselves so ORB-SLAM3 receives frames in
  // the same orientation as the camera calibration YAML assumes.
  const CGAffineTransform preferredTransform = videoTrack.preferredTransform;
  const double transformAngleDeg = atan2(preferredTransform.b, preferredTransform.a) * 180.0 / M_PI;
  const int rotationDegrees = (((int)round(transformAngleDeg) % 360) + 360) % 360;
  int cvRotateCode = -1;
  if (rotationDegrees == 90)       cvRotateCode = cv::ROTATE_90_CLOCKWISE;
  else if (rotationDegrees == 180) cvRotateCode = cv::ROTATE_180;
  else if (rotationDegrees == 270) cvRotateCode = cv::ROTATE_90_COUNTERCLOCKWISE;

  sitewalk_orbslam3_ios::RunOptions options;
  options.vocabularyPath = vocabularyPath.UTF8String ?: "";
  options.settingsPath = settingsPath.UTF8String ?: "";
  options.fps = fps > 0 ? fps : 10.0;

  if (progress) {
    NSString *rotationNote = rotationDegrees > 0
        ? [NSString stringWithFormat:@", correcting %d° rotation", rotationDegrees]
        : @"";
    NSString *modeMsg;
    if (isDualFisheyeVideo) {
      modeMsg = [NSString stringWithFormat:
          @"Detected dual-fisheye 360° video (%.0f×%.0f) — cropping one lens → KannalaBrandt8%@",
          videoNaturalSize.width, videoNaturalSize.height, rotationNote];
    } else if (isSingleFisheyeVideo) {
      modeMsg = [NSString stringWithFormat:
          @"Detected single-lens fisheye video (%.0f×%.0f) — full frame → KannalaBrandt8%@",
          videoNaturalSize.width, videoNaturalSize.height, rotationNote];
    } else {
      modeMsg = [NSString stringWithFormat:
          @"Detected perspective video (%.0f×%.0f) — using PinHole model%@",
          videoNaturalSize.width, videoNaturalSize.height, rotationNote];
    }
    progress(modeMsg);
  }

  // Reuse the cached session if the vocab and settings paths match so the
  // 139 MB vocabulary does not have to be reloaded from disk on every video.
  BOOL pathsMatch = [_cachedVocabularyPath isEqualToString:vocabularyPath] &&
                    [_cachedSettingsPath isEqualToString:settingsPath];
  if (_cachedSession && _cachedSession->is_open() && pathsMatch) {
    if (progress) progress(@"Reusing cached ORB-SLAM3 vocabulary. Resetting map for new video...");
    _cachedSession->reset();
  } else {
    if (progress) progress(@"Loading ORB-SLAM3 vocabulary (first time — may take several minutes)...");
    _cachedSession = std::make_unique<sitewalk_orbslam3_ios::MonocularSession>(options);
    _cachedVocabularyPath = vocabularyPath;
    _cachedSettingsPath = settingsPath;
  }
  sitewalk_orbslam3_ios::MonocularSession& session = *_cachedSession;
  if (!session.is_open()) {
    NSString *message = [NSString stringWithUTF8String:session.error_message().c_str()];
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:9
                               userInfo:@{NSLocalizedDescriptionKey: message ?: @"Could not open ORB-SLAM3 session"}];
    }
    // Evict the broken session so the next call tries again.
    _cachedSession.reset();
    _cachedVocabularyPath = nil;
    _cachedSettingsPath = nil;
    return nil;
  }

  AVAssetReader *reader = [[AVAssetReader alloc] initWithAsset:asset error:error];
  if (reader == nil) {
    return nil;
  }

  NSDictionary *outputSettings = @{
    (NSString *)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_420YpCbCr8BiPlanarFullRange)
  };
  AVAssetReaderTrackOutput *output = [[AVAssetReaderTrackOutput alloc] initWithTrack:videoTrack outputSettings:outputSettings];
  output.alwaysCopiesSampleData = NO;
  if (![reader canAddOutput:output]) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:10
                               userInfo:@{NSLocalizedDescriptionKey: @"Could not add AVAssetReader video output"}];
    }
    return nil;
  }
  [reader addOutput:output];

  if (![reader startReading]) {
    if (error != nil) {
      *error = reader.error ?: [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                                   code:11
                                               userInfo:@{NSLocalizedDescriptionKey: @"Could not start reading video"}];
    }
    return nil;
  }

	  const double sampleInterval = 1.0 / MAX(options.fps, 0.001);
	  double nextSampleTimestamp = 0.0;
	  double firstTimestamp = -1.0;
	  NSUInteger decodedFrames = 0;
	  NSUInteger fedFrames = 0;
	  NSUInteger consecutiveFailures = 0;
	  BOOL reportedCalibrationWarning = NO;
	  NSMutableArray<NSDictionary *> *trajectory = [NSMutableArray array];

  const double videoDuration = CMTimeGetSeconds(asset.duration);
  const NSUInteger estimatedFrames = (NSUInteger)MAX(1, videoDuration * options.fps);
  const NSUInteger progressInterval = MAX(1, estimatedFrames / 20);
  if (progress) progress(@"Processing video 0%");

  while (reader.status == AVAssetReaderStatusReading) {
    @autoreleasepool {
      CMSampleBufferRef sampleBuffer = [output copyNextSampleBuffer];
      if (sampleBuffer == nil) {
        break;
      }
      decodedFrames += 1;

      CMTime presentationTime = CMSampleBufferGetPresentationTimeStamp(sampleBuffer);
      double timestamp = CMTIME_IS_NUMERIC(presentationTime) ? CMTimeGetSeconds(presentationTime) : (double)decodedFrames / options.fps;
      if (!isfinite(timestamp)) {
        timestamp = (double)decodedFrames / options.fps;
      }
      if (firstTimestamp < 0.0) firstTimestamp = timestamp;
      timestamp -= firstTimestamp;

	      if (fedFrames > 0 && timestamp + 0.0001 < nextSampleTimestamp) {
	        CFRelease(sampleBuffer);
	        continue;
	      }
	      nextSampleTimestamp = timestamp + sampleInterval;

      CVImageBufferRef imageBuffer = CMSampleBufferGetImageBuffer(sampleBuffer);
      if (imageBuffer == nil) {
        CFRelease(sampleBuffer);
        continue;
      }

      CVPixelBufferLockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);
      const OSType pixelFormat = CVPixelBufferGetPixelFormatType(imageBuffer);
      unsigned char *baseAddress = nil;
      size_t width = 0;
      size_t height = 0;
      size_t bytesPerRow = 0;

      if (CVPixelBufferIsPlanar(imageBuffer) && CVPixelBufferGetPlaneCount(imageBuffer) > 0) {
        baseAddress = (unsigned char *)CVPixelBufferGetBaseAddressOfPlane(imageBuffer, 0);
        width = CVPixelBufferGetWidthOfPlane(imageBuffer, 0);
        height = CVPixelBufferGetHeightOfPlane(imageBuffer, 0);
        bytesPerRow = CVPixelBufferGetBytesPerRowOfPlane(imageBuffer, 0);
      } else if (pixelFormat == kCVPixelFormatType_OneComponent8) {
        baseAddress = (unsigned char *)CVPixelBufferGetBaseAddress(imageBuffer);
        width = CVPixelBufferGetWidth(imageBuffer);
        height = CVPixelBufferGetHeight(imageBuffer);
        bytesPerRow = CVPixelBufferGetBytesPerRow(imageBuffer);
      }

	      sitewalk_orbslam3_ios::PoseSample pose;
	      bool tracked = false;
	      if (baseAddress != nil && width > 0 && height > 0 && bytesPerRow >= width) {
	        cv::Mat rawFrame((int)height, (int)width, CV_8UC1, baseAddress, bytesPerRow);
	        cv::Mat decodedImage;
	        if (cvRotateCode >= 0) {
	          cv::rotate(rawFrame, decodedImage, cvRotateCode);
	        } else {
	          decodedImage = rawFrame;
	        }
	        const int frameWidth  = decodedImage.cols;
	        const int frameHeight = decodedImage.rows;
	        cv::Mat orbslamInput;
	        if (isSingleFisheyeVideo) {
	          // Single fisheye lens (square format, e.g. 3840×3840): resize the full frame directly.
	          cv::resize(decodedImage, orbslamInput, cv::Size(targetWidth, targetHeight), 0, 0, cv::INTER_AREA);
	        } else if (isDualFisheyeVideo) {
	          // Dual-fisheye: two lenses side by side (landscape 2:1) or stacked (portrait 1:2).
	          // Crop the first lens as a square from the origin corner.
	          const int lensSize = (frameWidth >= frameHeight)
	              ? MIN(frameWidth / 2, frameHeight)   // landscape: left half
	              : MIN(frameWidth, frameHeight / 2);  // portrait: top half
	          cv::Mat firstLens = decodedImage(cv::Rect(0, 0, lensSize, lensSize));
	          cv::resize(firstLens, orbslamInput, cv::Size(targetWidth, targetHeight), 0, 0, cv::INTER_AREA);
	        } else if (frameWidth == targetWidth && frameHeight == targetHeight) {
	          orbslamInput = decodedImage;
	        } else {
	          const double targetAspect = (double)targetWidth / (double)targetHeight;
	          int cropWidth  = frameWidth;
	          int cropHeight = frameHeight;
	          if ((double)cropWidth / (double)cropHeight > targetAspect) {
	            cropWidth = (int)llround((double)cropHeight * targetAspect);
	          } else {
	            cropHeight = (int)llround((double)cropWidth / targetAspect);
	          }
	          cropWidth  = MAX(1, MIN(cropWidth,  frameWidth));
	          cropHeight = MAX(1, MIN(cropHeight, frameHeight));
	          const int cropX = MAX(0, (frameWidth  - cropWidth)  / 2);
	          const int cropY = MAX(0, (frameHeight - cropHeight) / 2);
	          cv::Mat cropped = decodedImage(cv::Rect(cropX, cropY, cropWidth, cropHeight));
	          cv::resize(cropped, orbslamInput, cv::Size(targetWidth, targetHeight), 0, 0, cv::INTER_AREA);
	        }
	        if (fedFrames == 0) {
	          NSString *dimMsg = [NSString stringWithFormat:
	              @"Feeding ORB-SLAM3: raw pixel buffer %zu×%zu (stride %zu) → "
	               "rotated %d×%d → SLAM input %d×%d",
	              width, height, bytesPerRow,
	              frameWidth, frameHeight,
	              orbslamInput.cols, orbslamInput.rows];
	          NSLog(@"[Orbslam3] %@", dimMsg);
	          if (progress) progress(dimMsg);
	        }
	        fedFrames += 1;
	        tracked = session.track_monochrome_frame(
	            orbslamInput.data,
	            orbslamInput.cols,
	            orbslamInput.rows,
	            (int)orbslamInput.step,
	            timestamp,
	            &pose);
	      }
      CVPixelBufferUnlockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);
      CFRelease(sampleBuffer);

	      if (tracked) {
	        consecutiveFailures = 0;
	        [trajectory addObject:@{
          @"tx": @(pose.tx),
          @"ty": @(pose.ty),
          @"tz": @(pose.tz),
          @"qx": @(pose.qx),
          @"qy": @(pose.qy),
          @"qz": @(pose.qz),
          @"qw": @(pose.qw),
          @"timestamp": @(pose.timestampSeconds)
        }];
      } else if (fedFrames > 0) {
        consecutiveFailures += 1;
        if (progress && !reportedCalibrationWarning && consecutiveFailures >= 10) {
          reportedCalibrationWarning = YES;
          progress(@"Warning: tracking lost for 10+ consecutive frames — camera calibration may not match this video. Check that the correct YAML is selected and consider running a checkerboard calibration.");
        }
      }
      if (progress && decodedFrames % progressInterval == 0) {
        int pct = (int)MIN(99, (decodedFrames * 100) / estimatedFrames);
        NSString *poseInfo = trajectory.count > 0
            ? [NSString stringWithFormat:@" — %lu poses tracked", (unsigned long)trajectory.count]
            : (fedFrames < 10 ? @" — initializing..." : @" — no tracking yet");
        progress([NSString stringWithFormat:@"Processing video %d%%%@", pct, poseInfo]);
      }
    }
  }

  // Do NOT shut down the session here. The vocabulary stays in memory so the
  // next video can reuse it via reset() instead of reloading from disk.

  if (reader.status == AVAssetReaderStatusFailed) {
    if (error != nil) {
      *error = reader.error ?: [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                                   code:12
                                               userInfo:@{NSLocalizedDescriptionKey: @"Video reader failed while feeding ORB-SLAM3"}];
    }
    return nil;
  }

  if (trajectory.count < 2) {
    NSString *message = trajectory.count == 0
        ? @"ORB-SLAM3 did not return any tracked poses for this video"
        : @"ORB-SLAM3 returned too few tracked poses for a usable trajectory";
    if (session.error_message().length() > 0) {
      message = [message stringByAppendingFormat:@": %@", [NSString stringWithUTF8String:session.error_message().c_str()]];
    }
	    if (error != nil) {
	      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
	                                   code:13
	                               userInfo:@{
	                                 NSLocalizedDescriptionKey: message,
	                                 @"decodedFrameCount": @(decodedFrames),
	                                 @"fedFrameCount": @(fedFrames),
	                                 @"poseCount": @(trajectory.count),
	                                 @"orbslamInputWidth": @(SitewalkOrbslam3InputWidth),
	                                 @"orbslamInputHeight": @(SitewalkOrbslam3InputHeight)
	                               }];
	    }
	    return nil;
	  }

  NSArray<NSDictionary *> *coordinates = [self.class normalizedCoordinates:trajectory];
  NSNumber *durationSeconds = @(CMTimeGetSeconds(asset.duration));
  if (!isfinite(durationSeconds.doubleValue)) {
    durationSeconds = @(0);
  }

  NSError *imageError = nil;
  NSArray<NSDictionary *> *imageSamples = [self.class extractImagesFromAsset:asset
                                                                   captureId:captureId
                                                                  trajectory:trajectory
                                                             intervalSeconds:SitewalkImageExtractionIntervalSeconds
                                                                    progress:progress
                                                                       error:&imageError] ?: @[];
  NSMutableArray<NSString *> *imagePaths = [NSMutableArray arrayWithCapacity:imageSamples.count];
  for (NSDictionary *sample in imageSamples) {
    NSString *path = sample[@"path"];
    if ([path isKindOfClass:NSString.class] && path.length > 0) {
      [imagePaths addObject:path];
    }
  }

  NSMutableDictionary *metadata = [@{
    @"engine": @"ORB-SLAM3 iOS offline monocular",
    @"videoPath": videoPath,
    @"settingsPath": settingsPath,
    @"vocabularyPath": vocabularyPath,
    @"frameFps": @(options.fps),
    @"decodedFrameCount": @(decodedFrames),
    @"fedFrameCount": @(fedFrames),
    @"orbslamInputWidth": @(SitewalkOrbslam3InputWidth),
    @"orbslamInputHeight": @(SitewalkOrbslam3InputHeight),
    @"poseCount": @(trajectory.count),
    @"trajectoryDistance": @([self.class trajectoryDistance:trajectory]),
    @"warning": @"Monocular ORB-SLAM3 scale is arbitrary unless calibrated/scaled.",
    @"imageSamplingMode": @"distance",
    @"imageDistance": @(SitewalkImageExtractionDistance),
    @"imageFallbackIntervalSeconds": @(SitewalkImageExtractionIntervalSeconds),
    @"imageCount": @(imageSamples.count),
    @"imageExtractionMode": (imageSamples.count > 0 && [@"equirectangular" isEqualToString:imageSamples.firstObject[@"projection"]])
        ? @"insta360_stitched_equirectangular" : @"avfoundation_raw_fisheye",
    @"imageProjection": (imageSamples.count > 0)
        ? (imageSamples.firstObject[@"projection"] ?: @"unknown") : @"none"
  } mutableCopy];
  if (imageSamples.count > 0) {
    metadata[@"imageSamples"] = imageSamples;
    metadata[@"imagePaths"] = imagePaths;
    NSString *firstPath = imagePaths.firstObject;
    if (firstPath.length > 0) {
      metadata[@"imageDirectory"] = [firstPath stringByDeletingLastPathComponent];
    }
  }
  if (imageError != nil) {
    metadata[@"imageExtractionWarning"] = imageError.localizedDescription;
  }

  return @{
    @"captureId": captureId ?: @"",
    @"source": @"orbslam3_ios",
    @"startedAt": @(0),
    @"endedAt": durationSeconds,
    @"trajectory": trajectory,
    @"coordinates": coordinates,
    @"imagePaths": imagePaths,
    @"imageSamples": imageSamples,
    @"exportPath": @"",
    @"metadata": metadata
  };
}

+ (nullable NSArray<NSDictionary *> *)extractImagesFromAsset:(AVAsset *)asset
                                                   captureId:(NSString *)captureId
                                                  trajectory:(NSArray<NSDictionary *> *)trajectory
                                             intervalSeconds:(double)intervalSeconds
                                                    progress:(nullable void(^)(NSString *status))progress
                                                       error:(NSError **)error {
  const double duration = CMTimeGetSeconds(asset.duration);
  if (!isfinite(duration) || duration <= 0) {
    return @[];
  }

  NSError *directoryError = nil;
  NSURL *baseURL = [NSFileManager.defaultManager URLForDirectory:NSDocumentDirectory
                                                       inDomain:NSUserDomainMask
                                              appropriateForURL:nil
                                                         create:YES
                                                          error:&directoryError];
  if (baseURL == nil) {
    if (error != nil) *error = directoryError;
    return nil;
  }

  NSString *safeCaptureId = [(captureId.length > 0
      ? captureId
      : [NSString stringWithFormat:@"%ld", (long)NSDate.date.timeIntervalSince1970]) copy];
  safeCaptureId = [safeCaptureId stringByReplacingOccurrencesOfString:@"[^A-Za-z0-9._-]"
                                                           withString:@"_"
                                                              options:NSRegularExpressionSearch
                                                                range:NSMakeRange(0, safeCaptureId.length)];
  NSURL *imageDirectory = [[[[baseURL URLByAppendingPathComponent:@"Downloads" isDirectory:YES]
    URLByAppendingPathComponent:@"Sitewalk" isDirectory:YES]
    URLByAppendingPathComponent:@"Captures" isDirectory:YES]
    URLByAppendingPathComponent:safeCaptureId isDirectory:YES];
  imageDirectory = [imageDirectory URLByAppendingPathComponent:@"Images" isDirectory:YES];

  if (![NSFileManager.defaultManager createDirectoryAtURL:imageDirectory
                              withIntermediateDirectories:YES
                                               attributes:nil
                                                    error:&directoryError]) {
    if (error != nil) *error = directoryError;
    return nil;
  }

  const double step = MAX(intervalSeconds, 0.1);
  NSArray<NSNumber *> *sampleTimestamps = [self imageTimestampsFromTrajectory:trajectory
                                                                  minDistance:SitewalkImageExtractionDistance
                                                                     duration:duration];
  NSUInteger expectedCount = sampleTimestamps.count > 0
      ? sampleTimestamps.count
      : (NSUInteger)floor(duration / step) + 1;
  NSLog(@"[Sitewalk] extractImages: video %.1fs, distance %.2f, %lu distance frames, fallback step %.1fs, dir=%@",
        duration, SitewalkImageExtractionDistance, (unsigned long)sampleTimestamps.count, step, imageDirectory.path);
  if (progress != nil) {
    progress(sampleTimestamps.count > 0
        ? [NSString stringWithFormat:@"Extracting %lu distance-based images from video...", (unsigned long)expectedCount]
        : [NSString stringWithFormat:@"Extracting %lu time-based images from video...", (unsigned long)expectedCount]);
  }

#if __has_include(<INSCoreMedia/INSCoreMedia.h>)
  NSURL *stitchedVideoURL = [self exportStitchedVideoFromAsset:asset
                                                     captureId:safeCaptureId
                                                imageDirectory:imageDirectory
                                                      progress:progress
                                                         error:error];
  if (stitchedVideoURL != nil && [NSFileManager.defaultManager fileExistsAtPath:stitchedVideoURL.path]) {
    AVURLAsset *stitchedAsset = [AVURLAsset URLAssetWithURL:stitchedVideoURL options:nil];
    NSArray<NSDictionary *> *stitchedSamples = [self extractJpegFramesFromAsset:stitchedAsset
                                                                 imageDirectory:imageDirectory
                                                                intervalSeconds:step
                                                                     timestamps:sampleTimestamps
                                                                     projection:@"equirectangular"
                                                                         prefix:@"pano"
                                                                       progress:progress
                                                                          error:error] ?: @[];
    if (stitchedSamples.count > 0) {
      NSLog(@"[Sitewalk] extractImages: extracted %lu equirectangular frames from stitched video",
            (unsigned long)stitchedSamples.count);
      return stitchedSamples;
    }
    NSLog(@"[Sitewalk] extractImages: stitched video produced 0 JPG frames; falling back to raw AVFoundation frames");
  }

  // Keep the older offscreen still-frame path behind a hard runtime gate. It can
  // throw EXC_BAD_ACCESS on downloaded dual-track X5 videos.
  if (SitewalkEnableExperimentalOffscreenExtraction) {
    __block NSArray<NSDictionary *> *stitched = nil;
    __block NSError *stitchError = nil;
    void (^block)(void) = ^{
      stitched = [self extractStitchedImagesFromAsset:asset
                                           captureId:captureId
                                                step:step
                                      imageDirectory:imageDirectory
                                            progress:progress
                                               error:&stitchError];
    };
    if (NSThread.isMainThread) {
      block();
    } else {
      dispatch_sync(dispatch_get_main_queue(), block);
    }
    if (stitched.count > 0) {
      NSLog(@"[Sitewalk] extractImages: stitched %lu equirectangular frames via INSCoreMedia",
            (unsigned long)stitched.count);
      if (progress != nil) {
        progress([NSString stringWithFormat:@"Extracted %lu stitched 360° images",
                  (unsigned long)stitched.count]);
      }
      return stitched;
    }
    NSLog(@"[Sitewalk] extractImages: INSCoreMedia produced 0 frames (%@), falling back to AVAssetImageGenerator",
          stitchError.localizedDescription ?: @"no error detail");
    if (error != nil && *error == nil && stitchError != nil) *error = stitchError;
  } else {
    NSLog(@"[Sitewalk] extractImages: experimental offscreen still extraction disabled");
  }
#endif

  return [self extractJpegFramesFromAsset:asset
                           imageDirectory:imageDirectory
                          intervalSeconds:step
                                timestamps:sampleTimestamps
                               projection:@"raw_fisheye"
                                   prefix:@"frame"
                                 progress:progress
                                    error:error];
}

#if __has_include(<INSCoreMedia/INSCoreMedia.h>)
+ (nullable NSURL *)exportStitchedVideoFromAsset:(AVAsset *)asset
                                       captureId:(NSString *)captureId
                                  imageDirectory:(NSURL *)imageDirectory
                                        progress:(nullable void(^)(NSString *status))progress
                                           error:(NSError **)error {
  NSURL *inputURL = [asset isKindOfClass:AVURLAsset.class]
      ? ((AVURLAsset *)asset).URL : nil;
  if (inputURL == nil || inputURL.path.length == 0) {
    return nil;
  }

  NSURL *captureDirectory = [imageDirectory URLByDeletingLastPathComponent];
  NSURL *stitchedDirectory = [captureDirectory URLByAppendingPathComponent:@"Stitched" isDirectory:YES];
  NSError *directoryError = nil;
  if (![NSFileManager.defaultManager createDirectoryAtURL:stitchedDirectory
                              withIntermediateDirectories:YES
                                               attributes:nil
                                                    error:&directoryError]) {
    if (error != nil && *error == nil) *error = directoryError;
    return nil;
  }

  NSString *filename = [NSString stringWithFormat:@"%@_stitched.mp4", captureId.length > 0 ? captureId : @"capture"];
  NSURL *outputURL = [stitchedDirectory URLByAppendingPathComponent:filename];
  [NSFileManager.defaultManager removeItemAtURL:outputURL error:nil];

  NSURL *cacheURL = [stitchedDirectory URLByAppendingPathComponent:@"Cache" isDirectory:YES];
  [NSFileManager.defaultManager createDirectoryAtURL:cacheURL
                        withIntermediateDirectories:YES
                                         attributes:nil
                                              error:nil];

  if (progress != nil) {
    progress(@"Exporting stitched 360° video...");
  }
  NSLog(@"[Sitewalk] stitchedExport: %@ → %@", inputURL.lastPathComponent, outputURL.lastPathComponent);

  INSExportSimplify *exporter = [[INSExportSimplify alloc] initWithURLs:@[inputURL] outputUrl:outputURL];
  exporter.width = SitewalkExtractedPanoImageWidth;
  exporter.height = SitewalkExtractedPanoImageHeight;
  exporter.bitrate = SitewalkStitchedVideoBitrate;
  exporter.renderType = INSDisplayTypePlaneStitch;
  exporter.opticalFlowType = INSOpticalFlowTypeDynamicStitch;
  exporter.imageLayout = INSImageLayoutRespective2Images;
  exporter.protectType = INSOffsetConvertOptionNone;
  exporter.stabMode = INSStabilizerStabModeOff;
  exporter.colorFusion = NO;
  exporter.colorPlus = NO;
  exporter.assetCachePath = cacheURL.path;

  SitewalkExportSimplifyDelegate *delegate = [[SitewalkExportSimplifyDelegate alloc] init];
  exporter.exportManagedelegate = delegate;

  NSError *startError = [exporter start];
  if (startError != nil) {
    NSLog(@"[Sitewalk] stitchedExport: start failed: %@", startError.localizedDescription);
    if (error != nil && *error == nil) *error = startError;
    [exporter shutDown];
    return nil;
  }

  const double duration = CMTimeGetSeconds(asset.duration);
  const int64_t timeoutSeconds = (int64_t)MAX(60.0, (isfinite(duration) ? duration * 6.0 : 60.0));
  dispatch_time_t timeout = dispatch_time(DISPATCH_TIME_NOW, timeoutSeconds * NSEC_PER_SEC);
  long waitResult = dispatch_semaphore_wait(delegate.semaphore, timeout);

  if (waitResult != 0) {
    NSLog(@"[Sitewalk] stitchedExport: timed out after %llds", timeoutSeconds);
    [exporter cancel];
    [exporter shutDown];
    if (error != nil && *error == nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:18
                               userInfo:@{NSLocalizedDescriptionKey: @"Timed out exporting stitched 360° video"}];
    }
    return nil;
  }

  NSError *exportError = delegate.error;
  INSExporter2State state = delegate.state;
  [exporter shutDown];

  if (state != INSExporter2StateComplete) {
    NSLog(@"[Sitewalk] stitchedExport: ended with state=%ld error=%@",
          (long)state, exportError.localizedDescription ?: @"none");
    if (error != nil && *error == nil) {
      *error = exportError ?: [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                                  code:19
                                              userInfo:@{NSLocalizedDescriptionKey: @"Stitched 360° video export did not complete"}];
    }
    return nil;
  }

  NSDictionary *attrs = [NSFileManager.defaultManager attributesOfItemAtPath:outputURL.path error:nil];
  unsigned long long bytes = [attrs[NSFileSize] unsignedLongLongValue];
  if (bytes < 1024 * 1024) {
    NSLog(@"[Sitewalk] stitchedExport: output too small (%llu bytes)", bytes);
    if (error != nil && *error == nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:20
                               userInfo:@{NSLocalizedDescriptionKey: @"Stitched 360° video export produced no usable file"}];
    }
    return nil;
  }

  NSLog(@"[Sitewalk] stitchedExport: complete (%llu bytes)", bytes);
  if (progress != nil) {
    progress(@"Extracting 360° images from stitched video...");
  }
  return outputURL;
}
#endif

+ (nullable NSArray<NSDictionary *> *)extractJpegFramesFromAsset:(AVAsset *)asset
                                                  imageDirectory:(NSURL *)imageDirectory
                                                 intervalSeconds:(double)step
                                                     timestamps:(NSArray<NSNumber *> *)timestamps
                                                      projection:(NSString *)projection
                                                          prefix:(NSString *)prefix
                                                        progress:(nullable void(^)(NSString *status))progress
                                                           error:(NSError **)error {
  const double duration = CMTimeGetSeconds(asset.duration);
  if (!isfinite(duration) || duration <= 0) {
    return @[];
  }
  NSMutableArray<NSNumber *> *requestedTimestamps = [NSMutableArray array];
  if (timestamps.count > 0) {
    for (NSNumber *timestamp in timestamps) {
      double seconds = timestamp.doubleValue;
      if (isfinite(seconds) && seconds >= 0 && seconds <= duration + 0.001) {
        [requestedTimestamps addObject:@(MIN(seconds, duration))];
      }
    }
  }
  if (requestedTimestamps.count == 0) {
    for (double timestamp = 0.0; timestamp <= duration + 0.001; timestamp += step) {
      [requestedTimestamps addObject:@(MIN(timestamp, duration))];
    }
  }

  const NSUInteger expectedCount = requestedTimestamps.count;
  NSMutableArray<NSDictionary *> *samples = [NSMutableArray array];
  NSUInteger index = 0;

  AVAssetImageGenerator *generator = [[AVAssetImageGenerator alloc] initWithAsset:asset];
  generator.appliesPreferredTrackTransform = YES;
  // Use 0.5 s tolerances for fast seeking; exact seeking is slow on large files.
  generator.requestedTimeToleranceBefore = CMTimeMakeWithSeconds(0.5, 600);
  generator.requestedTimeToleranceAfter  = CMTimeMakeWithSeconds(0.5, 600);
  // Scale down to a manageable size while preserving aspect ratio.
  generator.maximumSize = CGSizeMake(SitewalkExtractedPanoImageWidth, SitewalkExtractedPanoImageHeight);

  for (NSNumber *timestampNumber in requestedTimestamps) {
    @autoreleasepool {
      double timestamp = timestampNumber.doubleValue;
      CMTime requestedTime = CMTimeMakeWithSeconds(timestamp, 600);
      CMTime actualTime    = kCMTimeZero;
      NSError *genError    = nil;
      CGImageRef cgImage   = [generator copyCGImageAtTime:requestedTime
                                               actualTime:&actualTime
                                                    error:&genError];
      if (cgImage == nil) {
        NSLog(@"[Sitewalk] extractImages: frame at %.2fs failed: %@",
              timestamp, genError.localizedDescription);
        if (genError != nil && error != nil && *error == nil) {
          *error = genError;
        }
        continue;
      }

      const size_t fw = CGImageGetWidth(cgImage);
      const size_t fh = CGImageGetHeight(cgImage);
      const long   ms = llround(CMTimeGetSeconds(actualTime) * 1000.0);

      NSString *filename = [NSString stringWithFormat:@"%@_%04lu_%06ldms.jpg",
                            prefix, (unsigned long)index, ms];
      NSURL *fileURL = [imageDirectory URLByAppendingPathComponent:filename];
      NSError *writeError = nil;
      BOOL wrote = [self writeJpegImage:cgImage
                                  toURL:fileURL
                                quality:SitewalkExtractedImageJpegQuality
                                  error:&writeError];
      CGImageRelease(cgImage);

      if (!wrote) {
        NSLog(@"[Sitewalk] extractImages: writeJpeg failed at %.2fs: %@",
              timestamp, writeError.localizedDescription);
        if (writeError != nil && error != nil && *error == nil) {
          *error = writeError;
        }
        continue;
      }

      if (![self isReadableJpegAtURL:fileURL width:(int)fw height:(int)fh]) {
        NSLog(@"[Sitewalk] extractImages: readability check failed at %.2fs (%zu×%zu) → %@",
              timestamp, fw, fh, filename);
        [NSFileManager.defaultManager removeItemAtURL:fileURL error:nil];
        continue;
      }

      [samples addObject:@{
        @"path":       fileURL.path,
        @"timestamp":  @(CMTimeGetSeconds(actualTime)),
        @"width":      @(fw),
        @"height":     @(fh),
        @"projection": projection
      }];
      NSLog(@"[Sitewalk] extractImages: saved frame %lu at %.2fs (%zu×%zu) → %@",
            (unsigned long)index + 1, CMTimeGetSeconds(actualTime), fw, fh, filename);
      index += 1;
    }
  }

  NSLog(@"[Sitewalk] extractImages: done — %lu/%lu frames saved",
        (unsigned long)samples.count, (unsigned long)expectedCount);
  if (progress != nil) {
    progress([NSString stringWithFormat:@"Extracted %lu %@ images from video",
              (unsigned long)samples.count, projection]);
  }
  return samples;
}

+ (NSArray<NSNumber *> *)imageTimestampsFromTrajectory:(NSArray<NSDictionary *> *)points
                                           minDistance:(double)minDistance
                                              duration:(double)duration {
  if (points.count == 0 || !isfinite(duration) || duration <= 0) {
    return @[];
  }

  NSMutableArray<NSNumber *> *timestamps = [NSMutableArray array];
  NSDictionary *last = nil;
  for (NSDictionary *point in points) {
    NSNumber *tx = point[@"tx"];
    NSNumber *ty = point[@"ty"];
    NSNumber *tz = point[@"tz"];
    NSNumber *timestamp = point[@"timestamp"];
    if (![tx isKindOfClass:NSNumber.class] ||
        ![ty isKindOfClass:NSNumber.class] ||
        ![tz isKindOfClass:NSNumber.class] ||
        ![timestamp isKindOfClass:NSNumber.class]) {
      continue;
    }

    double seconds = timestamp.doubleValue;
    if (!isfinite(seconds) || seconds < 0 || seconds > duration + 0.5) {
      continue;
    }

    if (last == nil) {
      [timestamps addObject:@(MIN(seconds, duration))];
      last = point;
      continue;
    }

    double dx = tx.doubleValue - [last[@"tx"] doubleValue];
    double dy = ty.doubleValue - [last[@"ty"] doubleValue];
    double dz = tz.doubleValue - [last[@"tz"] doubleValue];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    if (isfinite(distance) && distance >= minDistance) {
      [timestamps addObject:@(MIN(seconds, duration))];
      last = point;
    }
  }

  NSLog(@"[Sitewalk] extractImages: selected %lu/%lu trajectory timestamps at distance %.2f",
        (unsigned long)timestamps.count, (unsigned long)points.count, minDistance);
  return timestamps;
}

+ (BOOL)writeJpegImage:(CGImageRef)imageRef
                 toURL:(NSURL *)url
               quality:(CGFloat)quality
                 error:(NSError **)error {
  CGImageDestinationRef destination = CGImageDestinationCreateWithURL(
      (__bridge CFURLRef)url,
      CFSTR("public.jpeg"),
      1,
      nil);
  if (destination == nil) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:15
                               userInfo:@{NSLocalizedDescriptionKey: @"Could not create JPEG destination"}];
    }
    return NO;
  }
  NSDictionary *options = @{
    (NSString *)kCGImageDestinationLossyCompressionQuality: @(quality),
    (NSString *)kCGImagePropertyOrientation: @1
  };
  CGImageDestinationAddImage(destination, imageRef, (__bridge CFDictionaryRef)options);
  BOOL ok = CGImageDestinationFinalize(destination);
  CFRelease(destination);
  if (!ok) {
    if (error != nil) {
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:16
                               userInfo:@{NSLocalizedDescriptionKey: @"Could not finalize JPEG image"}];
    }
    return NO;
  }
  NSDictionary *attributes = [NSFileManager.defaultManager attributesOfItemAtPath:url.path error:nil];
  NSNumber *fileSize = attributes[NSFileSize];
  return fileSize.unsignedIntegerValue >= SitewalkMinimumJpegByteCount;
}

+ (BOOL)isReadableJpegAtURL:(NSURL *)url width:(int)width height:(int)height {
  CGImageSourceRef source = CGImageSourceCreateWithURL((__bridge CFURLRef)url, nil);
  if (source == nil) {
    return NO;
  }
  NSDictionary *properties = (__bridge_transfer NSDictionary *)CGImageSourceCopyPropertiesAtIndex(source, 0, nil);
  CFRelease(source);
  NSNumber *pixelWidth  = properties[(NSString *)kCGImagePropertyPixelWidth];
  NSNumber *pixelHeight = properties[(NSString *)kCGImagePropertyPixelHeight];
  // Accept any non-zero dimensions — the renderer may produce a slightly
  // different size than requested, but the image is still valid.
  return pixelWidth.intValue > 0 && pixelHeight.intValue > 0;
}

+ (BOOL)isLikelyBlankImage:(CGImageRef)imageRef red:(int *)red green:(int *)green blue:(int *)blue variance:(double *)variance {
  if (imageRef == nil) {
    return YES;
  }

  const int sampleSize = 16;
  unsigned char pixels[sampleSize * sampleSize * 4] = {0};
  CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();
  CGContextRef context = CGBitmapContextCreate(
      pixels,
      sampleSize,
      sampleSize,
      8,
      sampleSize * 4,
      colorSpace,
      kCGBitmapByteOrder32Big | kCGImageAlphaPremultipliedLast);
  CGColorSpaceRelease(colorSpace);
  if (context == nil) {
    return NO;
  }

  CGContextSetInterpolationQuality(context, kCGInterpolationLow);
  CGContextDrawImage(context, CGRectMake(0, 0, sampleSize, sampleSize), imageRef);
  CGContextRelease(context);

  double sumR = 0;
  double sumG = 0;
  double sumB = 0;
  double sumLuma = 0;
  double sumLumaSq = 0;
  const int count = sampleSize * sampleSize;
  for (int i = 0; i < count; i++) {
    const int offset = i * 4;
    const double r = pixels[offset + 0];
    const double g = pixels[offset + 1];
    const double b = pixels[offset + 2];
    const double luma = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    sumR += r;
    sumG += g;
    sumB += b;
    sumLuma += luma;
    sumLumaSq += luma * luma;
  }

  const double mean = sumLuma / count;
  const double var = MAX(0.0, (sumLumaSq / count) - (mean * mean));
  if (red != nil)   *red = (int)llround(sumR / count);
  if (green != nil) *green = (int)llround(sumG / count);
  if (blue != nil)  *blue = (int)llround(sumB / count);
  if (variance != nil) *variance = var;

  // The SDK's failed offscreen render is a nearly uniform grey texture.
  // Real indoor/outdoor frames still have meaningful luminance variation at 16x16.
  return var < 2.0;
}

+ (NSArray<NSDictionary *> *)normalizedCoordinates:(NSArray<NSDictionary *> *)samples {
  if (samples.count == 0) return @[];

  NSUInteger n = samples.count;

  // Compute centroid.
  double sumX = 0, sumY = 0, sumZ = 0;
  for (NSDictionary *s in samples) {
    sumX += [s[@"tx"] doubleValue];
    sumY += [s[@"ty"] doubleValue];
    sumZ += [s[@"tz"] doubleValue];
  }
  double mX = sumX / n, mY = sumY / n, mZ = sumZ / n;

  // 3×3 covariance matrix (upper triangle, symmetric).
  double c00=0, c01=0, c02=0, c11=0, c12=0, c22=0;
  for (NSDictionary *s in samples) {
    double dx = [s[@"tx"] doubleValue] - mX;
    double dy = [s[@"ty"] doubleValue] - mY;
    double dz = [s[@"tz"] doubleValue] - mZ;
    c00 += dx*dx; c01 += dx*dy; c02 += dx*dz;
    c11 += dy*dy; c12 += dy*dz; c22 += dz*dz;
  }

  // Power iteration → PC1 (direction of maximum variance).
  double p1x=1, p1y=0, p1z=0;
  for (int i = 0; i < 30; i++) {
    double qx = c00*p1x + c01*p1y + c02*p1z;
    double qy = c01*p1x + c11*p1y + c12*p1z;
    double qz = c02*p1x + c12*p1y + c22*p1z;
    double len = sqrt(qx*qx + qy*qy + qz*qz);
    if (len < 1e-14) break;
    p1x = qx/len; p1y = qy/len; p1z = qz/len;
  }

  // Deflate the covariance matrix to isolate the second eigenspace.
  double lam1 = p1x*(c00*p1x+c01*p1y+c02*p1z)
               +p1y*(c01*p1x+c11*p1y+c12*p1z)
               +p1z*(c02*p1x+c12*p1y+c22*p1z);
  double d00=c00-lam1*p1x*p1x, d01=c01-lam1*p1x*p1y, d02=c02-lam1*p1x*p1z;
  double d11=c11-lam1*p1y*p1y, d12=c12-lam1*p1y*p1z, d22=c22-lam1*p1z*p1z;

  // Pick a starting vector for PC2 that isn't parallel to PC1.
  double p2x, p2y, p2z;
  if (fabs(p1y) <= fabs(p1x) && fabs(p1y) <= fabs(p1z)) {
    p2x=0; p2y=1; p2z=0;
  } else if (fabs(p1x) <= fabs(p1y) && fabs(p1x) <= fabs(p1z)) {
    p2x=1; p2y=0; p2z=0;
  } else {
    p2x=0; p2y=0; p2z=1;
  }
  // Orthogonalize against PC1.
  double dot = p2x*p1x + p2y*p1y + p2z*p1z;
  p2x -= dot*p1x; p2y -= dot*p1y; p2z -= dot*p1z;
  double len2 = sqrt(p2x*p2x + p2y*p2y + p2z*p2z);
  if (len2 > 1e-14) { p2x/=len2; p2y/=len2; p2z/=len2; }

  // Power iteration on deflated matrix → PC2.
  for (int i = 0; i < 30; i++) {
    double qx = d00*p2x + d01*p2y + d02*p2z;
    double qy = d01*p2x + d11*p2y + d12*p2z;
    double qz = d02*p2x + d12*p2y + d22*p2z;
    double len = sqrt(qx*qx + qy*qy + qz*qz);
    if (len < 1e-14) break;
    p2x = qx/len; p2y = qy/len; p2z = qz/len;
  }

  // Log PCA variance fractions. PC1+PC2 < 90% means the path has significant
  // out-of-plane structure (camera tilt, stairs) and the top-down view is lossy.
  {
    double lam2 = MAX(0.0, p2x*(d00*p2x+d01*p2y+d02*p2z)
                         + p2y*(d01*p2x+d11*p2y+d12*p2z)
                         + p2z*(d02*p2x+d12*p2y+d22*p2z));
    double traceC = c00 + c11 + c22;
    if (traceC > 1e-14) {
      double lam3 = MAX(0.0, traceC - lam1 - lam2);
      NSLog(@"[SitewalkPCA] variance: PC1=%.1f%% PC2=%.1f%% PC3=%.1f%% (projection=%.1f%%)",
            100.0*lam1/traceC, 100.0*lam2/traceC, 100.0*lam3/traceC,
            100.0*(lam1+lam2)/traceC);
    }
  }

  // Project every sample onto (PC1, PC2) and collect range.
  double *projU = (double *)malloc(n * sizeof(double));
  double *projV = (double *)malloc(n * sizeof(double));
  double minU= DBL_MAX, maxU=-DBL_MAX, minV= DBL_MAX, maxV=-DBL_MAX;
  for (NSUInteger i = 0; i < n; i++) {
    NSDictionary *s = samples[i];
    double dx = [s[@"tx"] doubleValue] - mX;
    double dy = [s[@"ty"] doubleValue] - mY;
    double dz = [s[@"tz"] doubleValue] - mZ;
    double u = dx*p1x + dy*p1y + dz*p1z;
    double v = dx*p2x + dy*p2y + dz*p2z;
    projU[i] = u; projV[i] = v;
    if (u < minU) minU = u; if (u > maxU) maxU = u;
    if (v < minV) minV = v; if (v > maxV) maxV = v;
  }

  double span = MAX(MAX(maxU - minU, maxV - minV), 0.001);
  NSMutableArray<NSDictionary *> *coordinates = [NSMutableArray arrayWithCapacity:n];
  for (NSUInteger i = 0; i < n; i++) {
    double x = (projU[i] - minU) / span;
    double y = 1.0 - ((projV[i] - minV) / span);
    [coordinates addObject:@{
      @"x": @(MIN(MAX(x, 0.0), 1.0)),
      @"y": @(MIN(MAX(y, 0.0), 1.0))
    }];
  }
  free(projU);
  free(projV);
  return coordinates;
}

#if __has_include(<INSCoreMedia/INSCoreMedia.h>)
// Runs on the main thread (caller must dispatch_sync if not already on main).
// Returns nil or an empty array on failure; NSLog lines appear in the Xcode console.
+ (nullable NSMutableArray<NSDictionary *> *)extractStitchedImagesFromAsset:(AVAsset *)asset
                                                                  captureId:(NSString *)captureId
                                                                       step:(double)step
                                                             imageDirectory:(NSURL *)imageDirectory
                                                                   progress:(nullable void(^)(NSString *))progress
                                                                      error:(NSError **)error {
  NSURL *videoURL = [asset isKindOfClass:AVURLAsset.class]
      ? ((AVURLAsset *)asset).URL : nil;
  if (videoURL == nil) {
    NSLog(@"[Sitewalk] extractStitched: asset has no URL");
    return nil;
  }
  NSLog(@"[Sitewalk] extractStitched: opening %@", videoURL.lastPathComponent);

  NSArray<AVAssetTrack *> *vTracks = [asset tracksWithMediaType:AVMediaTypeVideo];
  int8_t trackCount = (int8_t)MAX(1, (int)vTracks.count);

  INSVideoFrameExtracter *extracter =
      [[INSVideoFrameExtracter alloc] initWithURL:videoURL
                                    mediaFileSize:0
                                  videoTracksCount:trackCount
                            reverseVideoTrackOrder:NO];
  extracter.decoderPreSettingDic = @{kdecoderPreSettingKeyPreferOfficialHwAccel: @YES};

  NSError *openError = [extracter open];
  if (openError != nil) {
    NSLog(@"[Sitewalk] extractStitched: open failed: %@", openError.localizedDescription);
    if (error != nil) *error = openError;
    return nil;
  }
  NSLog(@"[Sitewalk] extractStitched: file opened OK, track count=%d", (int)trackCount);

  INSFlatPanoOffscreenRender *renderer =
      [[INSFlatPanoOffscreenRender alloc] initWithRenderWidth:SitewalkExtractedPanoImageWidth
                                                       height:SitewalkExtractedPanoImageHeight];
  renderer.enableFingerSliding = NO;
  renderer.cropEdgeInset = UIEdgeInsetsZero;
  renderer.outputPixelFormat = INSPixelFormatTypeBGRA;
  // Do NOT set renderer.render.cameraType — the SDK auto-detects the model from
  // the INSPlayerImage metadata embedded in the video. Setting it to a generic
  // string like "Insta360" overrides the correct model-specific stitch parameters
  // and causes the renderer to produce blank grey output.
  NSLog(@"[Sitewalk] extractStitched: renderer created (%d×%d)",
        SitewalkExtractedPanoImageWidth, SitewalkExtractedPanoImageHeight);

  const double duration = CMTimeGetSeconds(asset.duration);
  NSMutableArray<NSDictionary *> *samples = [NSMutableArray array];
  NSUInteger index = 0;

  for (double timestamp = 0.0; timestamp <= duration + 0.001; timestamp += step) {
    @autoreleasepool {
      double ms = timestamp * 1000.0;
      NSError *seekError = [extracter seek:ms accurate:YES];
      if (seekError != nil) {
        NSLog(@"[Sitewalk] extractStitched: seek %.0fms failed: %@", ms, seekError.localizedDescription);
        if (error != nil && *error == nil) *error = seekError;
        continue;
      }

      NSError *frameError = nil;
      INSPlayerImage *playerImage = [extracter nextFrame:&frameError];
      if (playerImage == nil) {
        NSLog(@"[Sitewalk] extractStitched: nextFrame at %.0fms failed: %@", ms, frameError.localizedDescription);
        if (frameError != nil && error != nil && *error == nil) *error = frameError;
        continue;
      }

      [renderer setRenderPlayerImage:playerImage];

      // Let the SDK's display-link driven render pass run before readback.
      // Do not call singleMinimumResourceRender here: on device this SDK tears
      // down render resources after that call, producing grey frames and
      // occasional EXC_BAD_ACCESS on later frames.
      CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.1, false);
      UIImage *rawRendered = [renderer renderToImage];
      if (rawRendered == nil || rawRendered.CGImage == nil) {
        NSLog(@"[Sitewalk] extractStitched: renderToImage returned nil at %.0fms", ms);
        continue;
      }

      // Force a synchronous CPU pixel readback so the JPEG encoder sees the
      // completed render and not whatever state the backing texture is in.
      UIGraphicsBeginImageContextWithOptions(rawRendered.size, YES, 1.0);
      [rawRendered drawAtPoint:CGPointZero];
      UIImage *image = UIGraphicsGetImageFromCurrentImageContext();
      UIGraphicsEndImageContext();
      if (image == nil || image.CGImage == nil) {
        NSLog(@"[Sitewalk] extractStitched: CPU readback failed at %.0fms", ms);
        continue;
      }

      int avgR = 0;
      int avgG = 0;
      int avgB = 0;
      double lumaVariance = 0;
      if ([self isLikelyBlankImage:image.CGImage
                               red:&avgR
                             green:&avgG
                              blue:&avgB
                          variance:&lumaVariance]) {
        NSLog(@"[Sitewalk] extractStitched: skipped blank/grey pano at %.0fms — avg RGB=(%d,%d,%d), luma variance=%.2f",
              ms, avgR, avgG, avgB, lumaVariance);
        if (error != nil && *error == nil) {
          *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                       code:17
                                   userInfo:@{NSLocalizedDescriptionKey: @"INSCoreMedia rendered blank grey panorama frames"}];
        }
        continue;
      }

      long ptsMs = llround(playerImage.pts_ms);
      NSString *filename = [NSString stringWithFormat:@"pano_%04lu_%06ldms.jpg",
                            (unsigned long)index, ptsMs];
      NSURL *fileURL = [imageDirectory URLByAppendingPathComponent:filename];
      NSError *writeError = nil;
      if (![self writeJpegImage:image.CGImage
                          toURL:fileURL
                        quality:SitewalkExtractedImageJpegQuality
                          error:&writeError]) {
        NSLog(@"[Sitewalk] extractStitched: writeJpeg failed at %.0fms: %@", ms, writeError.localizedDescription);
        if (writeError != nil && error != nil && *error == nil) *error = writeError;
        continue;
      }
      if (![self isReadableJpegAtURL:fileURL
                               width:SitewalkExtractedPanoImageWidth
                              height:SitewalkExtractedPanoImageHeight]) {
        NSLog(@"[Sitewalk] extractStitched: readability check failed at %.0fms", ms);
        [NSFileManager.defaultManager removeItemAtURL:fileURL error:nil];
        continue;
      }

      [samples addObject:@{
        @"path":       fileURL.path,
        @"timestamp":  @(playerImage.pts_ms / 1000.0),
        @"width":      @(SitewalkExtractedPanoImageWidth),
        @"height":     @(SitewalkExtractedPanoImageHeight),
        @"projection": @"equirectangular"
      }];
      NSLog(@"[Sitewalk] extractStitched: saved pano %lu at %.0fms — avg RGB=(%d,%d,%d), luma variance=%.2f → %@",
            (unsigned long)index + 1, ms, avgR, avgG, avgB, lumaVariance, filename);
      index += 1;
    }
  }
  [extracter close];
  NSLog(@"[Sitewalk] extractStitched: done — %lu frames", (unsigned long)samples.count);
  return samples;
}
#endif

+ (double)trajectoryDistance:(NSArray<NSDictionary *> *)samples {
  double total = 0.0;
  NSDictionary *previous = nil;
  for (NSDictionary *current in samples) {
    if (previous != nil) {
      double dx = [current[@"tx"] doubleValue] - [previous[@"tx"] doubleValue];
      double dy = [current[@"ty"] doubleValue] - [previous[@"ty"] doubleValue];
      double dz = [current[@"tz"] doubleValue] - [previous[@"tz"] doubleValue];
      total += sqrt(dx * dx + dy * dy + dz * dz);
    }
    previous = current;
  }
  return total;
}
#endif

@end
