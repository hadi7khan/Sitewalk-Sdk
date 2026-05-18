#import "Orbslam3OfflineProcessor.h"

#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>

#include <float.h>
#include <math.h>

#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
#import "../Orbslam3/include/sitewalk_orbslam3_ios.hpp"
#endif

static NSString * const SitewalkOrbslam3ErrorDomain = @"com.example.sitewalk.orbslam3";

@implementation Orbslam3OfflineProcessor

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

  NSString *resolvedSettingsPath = [self.class resolveResourcePath:settingsPath
                                                          filename:@"insta360_perspective_monocular"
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

  sitewalk_orbslam3_ios::RunOptions options;
  options.vocabularyPath = vocabularyPath.UTF8String ?: "";
  options.settingsPath = settingsPath.UTF8String ?: "";
  options.fps = fps > 0 ? fps : 10.0;

  sitewalk_orbslam3_ios::MonocularSession session(options);
  if (!session.is_open()) {
    if (error != nil) {
      NSString *message = [NSString stringWithUTF8String:session.error_message().c_str()];
      *error = [NSError errorWithDomain:SitewalkOrbslam3ErrorDomain
                                   code:9
                               userInfo:@{NSLocalizedDescriptionKey: message ?: @"Could not open ORB-SLAM3 session"}];
    }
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
  NSUInteger decodedFrames = 0;
  NSUInteger sampledFrames = 0;
  NSMutableArray<NSDictionary *> *trajectory = [NSMutableArray array];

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

      if (sampledFrames > 0 && timestamp + 0.0001 < nextSampleTimestamp) {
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
        tracked = session.track_monochrome_frame(
            baseAddress,
            (int)width,
            (int)height,
            (int)bytesPerRow,
            timestamp,
            &pose);
      }
      CVPixelBufferUnlockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);
      CFRelease(sampleBuffer);

      if (tracked) {
        sampledFrames += 1;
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
      }
    }
  }

  session.shutdown();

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
                               userInfo:@{NSLocalizedDescriptionKey: message}];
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
      @"sampledFrameCount": @(sampledFrames),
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
