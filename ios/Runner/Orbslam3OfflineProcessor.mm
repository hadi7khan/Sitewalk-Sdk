#import "Orbslam3OfflineProcessor.h"

#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>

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

  return @{
    @"captureId": captureId ?: @"",
    @"source": @"orbslam3_ios",
    @"startedAt": @(0),
    @"endedAt": durationSeconds,
    @"trajectory": trajectory,
    @"coordinates": coordinates,
    @"exportPath": @"",
    @"metadata": @{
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
      @"warning": @"Monocular ORB-SLAM3 scale is arbitrary unless calibrated/scaled."
    }
  };
}

+ (NSArray<NSDictionary *> *)normalizedCoordinates:(NSArray<NSDictionary *> *)samples {
  double minX = DBL_MAX;
  double maxX = -DBL_MAX;
  double minY = DBL_MAX;
  double maxY = -DBL_MAX;

  for (NSDictionary *sample in samples) {
    double x = [sample[@"tx"] doubleValue];
    double y = [sample[@"tz"] doubleValue];
    minX = MIN(minX, x);
    maxX = MAX(maxX, x);
    minY = MIN(minY, y);
    maxY = MAX(maxY, y);
  }

  double span = MAX(MAX(maxX - minX, maxY - minY), 0.001);
  NSMutableArray<NSDictionary *> *coordinates = [NSMutableArray arrayWithCapacity:samples.count];
  for (NSDictionary *sample in samples) {
    double x = ([sample[@"tx"] doubleValue] - minX) / span;
    double y = 1.0 - (([sample[@"tz"] doubleValue] - minY) / span);
    [coordinates addObject:@{
      @"x": @(MIN(MAX(x, 0.0), 1.0)),
      @"y": @(MIN(MAX(y, 0.0), 1.0))
    }];
  }
  return coordinates;
}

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
