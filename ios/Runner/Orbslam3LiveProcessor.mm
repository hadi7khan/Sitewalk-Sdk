#import "Orbslam3LiveProcessor.h"

#if __has_include(<INSCameraSDK/INSCameraSDK.h>)

#import "Orbslam3OfflineProcessor.h"

#import <INSCameraSDK/INSCameraVideoFrame.h>
#import <CoreVideo/CoreVideo.h>
#import <CoreImage/CoreImage.h>
#import <ImageIO/ImageIO.h>
#import <QuartzCore/QuartzCore.h>

#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
#include <opencv2/imgproc.hpp>
#endif

#include <atomic>
#include <math.h>

// ── Constants ────────────────────────────────────────────────────────────────

static const int    SLAMFisheyeInputSize      = 640;    // target crop/resize
static const double SLAMSampleHz              = 10.0;   // SLAM frame rate cap
static const double SLAMImageTriggerDistance  = 0.45;   // SLAM units
static const int    SLAMPanoOutputWidth       = 4096;
static const int    SLAMPanoOutputHeight      = 2048;
static const double SLAMDualFisheyeAspect     = 1.9;    // width/height threshold
static const NSTimeInterval SLAMImageFallbackInterval = 8.0; // capture image every N seconds even if SLAM distance is small

// ── SLAM job (carries frame data to the high-stack compute thread) ────────────

@interface SLAMJob : NSObject
@property (nonatomic, strong) NSData *frameData;
@property (nonatomic) int width, height, stride;
@property (nonatomic) NSTimeInterval timestamp;
// Results written by _executeSlamJob: on the compute thread
@property (nonatomic) BOOL tracked;
@property (nonatomic) double tx, ty, tz, qx, qy, qz, qw;
@end
@implementation SLAMJob
@end

// ── Private interface ─────────────────────────────────────────────────────────

@interface Orbslam3LiveProcessor () {
  std::atomic<bool> _isRunning;
  std::atomic<bool> _pendingImageCapture;
  CVPixelBufferRef  _latestPanoBuffer;   // only touched on _imageQueue
}

@property (nonatomic, strong) FlutterMethodChannel *channel;
@property (nonatomic, strong) Orbslam3OfflineProcessor *offlineProcessor;

// Outputs (created in init, plugged into the media session by the caller)
@property (nonatomic, strong) INSCameraFishEyeOutput *fishEyeOutput;
@property (nonatomic, strong) INSCameraFlatPanoOutput *flatPanoOutput;

// Dispatch queues
@property (nonatomic, strong) dispatch_queue_t slamQueue;   // serial — fisheye delegate + throttling
@property (nonatomic, strong) dispatch_queue_t imageQueue;  // serial — image saves

// Dedicated SLAM compute thread (8 MB stack — GCD default 512 KB overflows ORB-SLAM3)
@property (nonatomic, strong) NSThread *slamComputeThread;

// Capture state
@property (nonatomic, copy)   NSString *captureId;
@property (nonatomic, assign) NSTimeInterval startedAt;
@property (nonatomic, assign) NSTimeInterval nextSampleTimestamp;

// Trajectory
@property (nonatomic, strong) NSMutableArray<NSDictionary *> *trajectory;
@property (nonatomic, assign) double lastTx;
@property (nonatomic, assign) double lastTy;
@property (nonatomic, assign) double lastTz;
@property (nonatomic, assign) BOOL   hasLastPoint;
@property (nonatomic, assign) double distanceSinceLastImage;

// Images
@property (nonatomic, strong) NSMutableArray<NSDictionary *> *imageSamples;
@property (nonatomic, assign) NSUInteger imageIndex;
@property (nonatomic, strong) NSURL *imageDirectory;
// Time-based fallback trigger (seconds since last image capture)
@property (nonatomic, assign) NSTimeInterval lastImageCaptureAt;

// Tracking status throttle
@property (nonatomic, assign) NSTimeInterval lastStatusAt;

// One-time frame-dimension log
@property (nonatomic, assign) BOOL didLogFrameDimensions;

@end

// ── Implementation ────────────────────────────────────────────────────────────

@implementation Orbslam3LiveProcessor

- (instancetype)initWithChannel:(FlutterMethodChannel *)channel
                      processor:(Orbslam3OfflineProcessor *)processor {
  self = [super init];
  if (self) {
    _channel          = channel;
    _offlineProcessor = processor;
    _isRunning.store(false);
    _pendingImageCapture.store(false);
    _latestPanoBuffer = nil;

    _slamQueue  = dispatch_queue_create("sitewalk.live.slam",  DISPATCH_QUEUE_SERIAL);
    _imageQueue = dispatch_queue_create("sitewalk.live.image", DISPATCH_QUEUE_SERIAL);

    // Dedicated compute thread with 8 MB stack for ORB-SLAM3.
    // GCD serial queues default to 512 KB which overflows during feature extraction.
    _slamComputeThread = [[NSThread alloc] initWithTarget:self
                                                 selector:@selector(_slamComputeThreadMain)
                                                   object:nil];
    _slamComputeThread.stackSize = 8 * 1024 * 1024;
    _slamComputeThread.qualityOfService = NSQualityOfServiceUtility;
    [_slamComputeThread start];

    // Fish-eye output — delivers raw dual-fisheye frames for SLAM.
    _fishEyeOutput = [[INSCameraFishEyeOutput alloc] initWithEnableAudio:NO];
    [_fishEyeOutput setDelegate:self onDispatchQueue:_slamQueue];

    // Flat-pano output — delivers GPU-stitched equirectangular frames for images.
    _flatPanoOutput = [[INSCameraFlatPanoOutput alloc]
        initWithOutputWidth:SLAMPanoOutputWidth
               outputHeight:SLAMPanoOutputHeight];
    _flatPanoOutput.outputPixelFormat      = kCVPixelFormatType_32BGRA;
    _flatPanoOutput.enableGyroStabilization = YES;
    [_flatPanoOutput setDelegate:self onDispatchQueue:_imageQueue];

    _trajectory   = [NSMutableArray array];
    _imageSamples = [NSMutableArray array];
  }
  return self;
}

- (void)dealloc {
  if (_latestPanoBuffer) {
    CVPixelBufferRelease(_latestPanoBuffer);
    _latestPanoBuffer = nil;
  }
}

// ── Public API ────────────────────────────────────────────────────────────────

- (void)startWithCaptureId:(NSString *)captureId
               settingsPath:(nullable NSString *)settingsPath {
  [_offlineProcessor resetForNewCapture];

  _captureId            = [captureId copy];
  _startedAt            = CACurrentMediaTime();
  _nextSampleTimestamp  = 0.0;
  _hasLastPoint         = NO;
  _lastTx = _lastTy = _lastTz = 0.0;
  _distanceSinceLastImage = 0.0;
  _imageIndex           = 0;
  _lastStatusAt         = 0.0;
  _lastImageCaptureAt   = 0.0;
  _didLogFrameDimensions = NO;
  _pendingImageCapture.store(false);

  [_trajectory   removeAllObjects];
  [_imageSamples removeAllObjects];

  _imageDirectory = [self makeImageDirectoryForCaptureId:captureId];

  _isRunning.store(true);

  [self notifyFlutter:@"onTrajectoryStarted"
           arguments:@{
             @"captureId": captureId,
             @"source": @"insta360_live",
             @"startedAt": @(_startedAt),
             @"status": @"Initializing live SLAM..."
           }];
}

// ── SLAM compute thread ───────────────────────────────────────────────────────

- (void)_slamComputeThreadMain {
  NSRunLoop *loop = [NSRunLoop currentRunLoop];
  [loop addPort:[NSMachPort port] forMode:NSDefaultRunLoopMode];
  while (![NSThread currentThread].isCancelled) {
    [loop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.5]];
  }
}

- (void)_executeSlamJob:(SLAMJob *)job {
  // Runs on _slamComputeThread — 8 MB stack, safe for ORB-SLAM3.
  // Use locals because &property is not valid in Objective-C.
  double tx = 0, ty = 0, tz = 0, qx = 0, qy = 0, qz = 0, qw = 1;
  BOOL tracked = [_offlineProcessor trackFrameData:(const unsigned char *)job.frameData.bytes
                                             width:job.width
                                            height:job.height
                                            stride:job.stride
                                         timestamp:job.timestamp
                                                tx:&tx ty:&ty tz:&tz
                                                qx:&qx qy:&qy qz:&qz qw:&qw];
  job.tracked = tracked;
  job.tx = tx; job.ty = ty; job.tz = tz;
  job.qx = qx; job.qy = qy; job.qz = qz; job.qw = qw;
}

- (NSDictionary *)stop {
  _isRunning.store(false);

  // Drain any in-flight SLAM frame (dispatch_sync waits for handleFisheyeFrame:,
  // which itself blocks via waitUntilDone:YES until _executeSlamJob: finishes).
  dispatch_sync(_slamQueue,  ^{});
  [_slamComputeThread cancel];

  dispatch_sync(_imageQueue, ^{
    // Release the retained pano buffer now that the queue is drained.
    if (_latestPanoBuffer) {
      CVPixelBufferRelease(_latestPanoBuffer);
      _latestPanoBuffer = nil;
    }
  });

  // Safe to read trajectory and imageSamples — no more concurrent writers.
  NSArray<NSDictionary *> *trajectory   = [_trajectory   copy];
  NSArray<NSDictionary *> *imageSamples = [_imageSamples copy];

  NSArray<NSString *> *imagePaths = [imageSamples valueForKey:@"path"];

  NSArray<NSDictionary *> *coordinates =
      [Orbslam3OfflineProcessor normalizedCoordinates:trajectory];

  NSTimeInterval endedAt = CACurrentMediaTime();
  double totalDistance   = [Orbslam3OfflineProcessor trajectoryDistance:trajectory];

  NSMutableDictionary *metadata = [@{
    @"engine":              @"ORB-SLAM3 iOS live monocular",
    @"poseCount":           @(trajectory.count),
    @"trajectoryDistance":  @(totalDistance),
    @"imageCount":          @(imageSamples.count),
    @"imageExtractionMode": @"live_insta360_flat_pano",
    @"imageProjection":     @"equirectangular",
    @"imageSamplingMode":   @"distance",
    @"imageDistance":       @(SLAMImageTriggerDistance)
  } mutableCopy];
  if (imageSamples.count > 0) {
    metadata[@"imageSamples"]   = imageSamples;
    metadata[@"imagePaths"]     = imagePaths;
    NSString *firstPath = imagePaths.firstObject;
    if (firstPath.length > 0) {
      metadata[@"imageDirectory"] = [firstPath stringByDeletingLastPathComponent];
    }
  }

  return @{
    @"captureId":   _captureId ?: @"",
    @"source":      @"insta360_live",
    @"startedAt":   @(_startedAt),
    @"endedAt":     @(endedAt),
    @"trajectory":  trajectory,
    @"coordinates": coordinates,
    @"imagePaths":  imagePaths ?: @[],
    @"imageSamples":imageSamples,
    @"exportPath":  @"",
    @"metadata":    metadata
  };
}

// ── INSCameraAVOutputDelegate ─────────────────────────────────────────────────

- (void)avOutput:(id<INSCameraAVOutput>)avOutput
didOutputVideoFrame:(INSCameraVideoFrame *)videoFrame {
  if (avOutput == _fishEyeOutput) {
    [self handleFisheyeFrame:videoFrame.pixelBuffer timestamp:videoFrame.timestamp];
  } else if (avOutput == _flatPanoOutput) {
    [self handlePanoFrame:videoFrame.pixelBuffer timestamp:videoFrame.timestamp];
  }
}

// ── Fisheye SLAM tracking ─────────────────────────────────────────────────────

- (void)handleFisheyeFrame:(CVPixelBufferRef)pixelBuffer timestamp:(NSTimeInterval)timestamp {
  if (!_isRunning.load()) return;

  // Throttle to SLAMSampleHz fps.
  if (_nextSampleTimestamp > 0 && timestamp < _nextSampleTimestamp) return;
  _nextSampleTimestamp = timestamp + (1.0 / SLAMSampleHz);

  CVPixelBufferLockBaseAddress(pixelBuffer, kCVPixelBufferLock_ReadOnly);

  unsigned char *yPlane = nil;
  size_t yWidth = 0, yHeight = 0, yStride = 0;

  if (CVPixelBufferIsPlanar(pixelBuffer) && CVPixelBufferGetPlaneCount(pixelBuffer) > 0) {
    yPlane  = (unsigned char *)CVPixelBufferGetBaseAddressOfPlane(pixelBuffer, 0);
    yWidth  = CVPixelBufferGetWidthOfPlane(pixelBuffer,  0);
    yHeight = CVPixelBufferGetHeightOfPlane(pixelBuffer, 0);
    yStride = CVPixelBufferGetBytesPerRowOfPlane(pixelBuffer, 0);
  } else {
    const OSType fmt = CVPixelBufferGetPixelFormatType(pixelBuffer);
    if (fmt == kCVPixelFormatType_OneComponent8) {
      yPlane  = (unsigned char *)CVPixelBufferGetBaseAddress(pixelBuffer);
      yWidth  = CVPixelBufferGetWidth(pixelBuffer);
      yHeight = CVPixelBufferGetHeight(pixelBuffer);
      yStride = CVPixelBufferGetBytesPerRow(pixelBuffer);
    }
  }

  if (!_didLogFrameDimensions && yPlane) {
    _didLogFrameDimensions = YES;
    const OSType fmt = CVPixelBufferGetPixelFormatType(pixelBuffer);
    NSLog(@"[SitewalkLive] fisheye frame: full=%zux%zu plane0=%zux%zu fmt=0x%08X planar=%d",
          CVPixelBufferGetWidth(pixelBuffer), CVPixelBufferGetHeight(pixelBuffer),
          yWidth, yHeight, fmt, (int)CVPixelBufferIsPlanar(pixelBuffer));
  }

  BOOL tracked = NO;
  double tx = 0, ty = 0, tz = 0, qx = 0, qy = 0, qz = 0, qw = 1;

  if (yPlane && yWidth > 0 && yHeight > 0 && yStride >= yWidth) {
#if defined(SITEWALK_ORBSLAM3_AVAILABLE)
    // Determine if this is a dual-fisheye frame (2:1 aspect).
    const double aspectRatio = (yHeight > 0) ? (double)yWidth / (double)yHeight : 0;
    const BOOL isDualFisheye = aspectRatio > SLAMDualFisheyeAspect;

    cv::Mat rawY((int)yHeight, (int)yWidth, CV_8UC1, yPlane, yStride);
    cv::Mat slamInput;

    if (isDualFisheye) {
      // Crop the first (left) lens — a square of side = frame height.
      int lensSize = (int)MIN(yWidth / 2, yHeight);
      cv::Mat firstLens = rawY(cv::Rect(0, 0, lensSize, lensSize));
      // Use INTER_AREA for downscaling (lensSize > target), INTER_LANCZOS4 for upscaling.
      const int interp = (lensSize >= SLAMFisheyeInputSize) ? cv::INTER_AREA : cv::INTER_LANCZOS4;
      cv::resize(firstLens, slamInput, cv::Size(SLAMFisheyeInputSize, SLAMFisheyeInputSize),
                 0, 0, interp);
    } else {
      // Single-lens fisheye or perspective — resize the full frame.
      const int interpFull = ((int)yWidth >= SLAMFisheyeInputSize) ? cv::INTER_AREA : cv::INTER_LANCZOS4;
      cv::resize(rawY, slamInput, cv::Size(SLAMFisheyeInputSize, SLAMFisheyeInputSize),
                 0, 0, interpFull);
    }

    // Route the tracking call through the high-stack compute thread.
    SLAMJob *job  = [[SLAMJob alloc] init];
    job.frameData = [NSData dataWithBytes:slamInput.data
                                   length:slamInput.rows * (size_t)slamInput.step];
    job.width     = slamInput.cols;
    job.height    = slamInput.rows;
    job.stride    = (int)slamInput.step;
    job.timestamp = timestamp;
    [self performSelector:@selector(_executeSlamJob:)
                 onThread:_slamComputeThread
               withObject:job
            waitUntilDone:YES];
    tracked = job.tracked;
    tx = job.tx; ty = job.ty; tz = job.tz;
    qx = job.qx; qy = job.qy; qz = job.qz; qw = job.qw;
#endif
  }

  CVPixelBufferUnlockBaseAddress(pixelBuffer, kCVPixelBufferLock_ReadOnly);

  if (!_isRunning.load()) return;

  if (tracked) {
    NSDictionary *point = @{
      @"tx": @(tx), @"ty": @(ty), @"tz": @(tz),
      @"qx": @(qx), @"qy": @(qy), @"qz": @(qz), @"qw": @(qw),
      @"timestamp": @(timestamp)
    };
    [_trajectory addObject:point];

    if (_hasLastPoint) {
      double dx = tx - _lastTx, dy = ty - _lastTy, dz = tz - _lastTz;
      double dist = sqrt(dx*dx + dy*dy + dz*dz);
      if (isfinite(dist)) _distanceSinceLastImage += dist;
    }
    _lastTx = tx; _lastTy = ty; _lastTz = tz;
    _hasLastPoint = YES;

    // Trigger image by SLAM distance OR by elapsed time (time-based fallback
    // ensures images are captured even when monocular scale is very small).
    NSTimeInterval now = CACurrentMediaTime();
    const BOOL distanceTrigger = (_distanceSinceLastImage >= SLAMImageTriggerDistance);
    const BOOL timeTrigger = (_lastImageCaptureAt > 0 &&
                              (now - _lastImageCaptureAt) >= SLAMImageFallbackInterval);
    const BOOL firstImageTrigger = (_lastImageCaptureAt == 0 &&
                                    _trajectory.count >= 10);  // wait for initialization
    if (distanceTrigger || timeTrigger || firstImageTrigger) {
      _distanceSinceLastImage = 0.0;
      _lastImageCaptureAt = now;
      _pendingImageCapture.store(true, std::memory_order_release);
    }

    [self notifyFlutter:@"onTrajectoryPoint" arguments:point];
  } else {
    // Rate-limit "initializing" status updates.
    NSTimeInterval now = CACurrentMediaTime();
    if (now - _lastStatusAt >= 1.5) {
      _lastStatusAt = now;
      [self notifyFlutter:@"onTrajectoryPoint"
               arguments:@{@"status": _trajectory.count == 0
                               ? @"Initializing live SLAM..."
                               : @"Tracking path..."}];
    }
    // Time-based fallback: continue periodic capture even when not tracking.
    if (_lastImageCaptureAt > 0 &&
        (now - _lastImageCaptureAt) >= SLAMImageFallbackInterval) {
      _lastImageCaptureAt = now;
      _pendingImageCapture.store(true, std::memory_order_release);
    }
  }

  // Unconditional wall-clock fallback: ensures first image fires ~5s after walk
  // starts even if SLAM never initializes, and periodic images every N seconds.
  if (_isRunning.load()) {
    NSTimeInterval now2 = CACurrentMediaTime();
    if (_lastImageCaptureAt == 0 && (now2 - _startedAt) >= 5.0) {
      _lastImageCaptureAt = now2;
      _pendingImageCapture.store(true, std::memory_order_release);
    } else if (_lastImageCaptureAt > 0 &&
               (now2 - _lastImageCaptureAt) >= SLAMImageFallbackInterval) {
      _lastImageCaptureAt = now2;
      _pendingImageCapture.store(true, std::memory_order_release);
    }
  }
}

// ── Flat-pano image capture ───────────────────────────────────────────────────

- (void)handlePanoFrame:(CVPixelBufferRef)pixelBuffer timestamp:(NSTimeInterval)timestamp {
  // Always retain the latest buffer so we always have the freshest frame.
  CVPixelBufferRetain(pixelBuffer);
  if (_latestPanoBuffer) CVPixelBufferRelease(_latestPanoBuffer);
  _latestPanoBuffer = pixelBuffer;

  // Check (and atomically clear) the capture trigger set by the SLAM queue.
  if (_pendingImageCapture.exchange(false, std::memory_order_acq_rel)) {
    NSUInteger index = _imageIndex++;
    // Retain for the async save; released inside savePanoBuffer.
    CVPixelBufferRetain(pixelBuffer);
    [self savePanoBuffer:pixelBuffer index:index timestamp:timestamp];
  }
}

- (void)savePanoBuffer:(CVPixelBufferRef)pixelBuffer
                 index:(NSUInteger)index
             timestamp:(NSTimeInterval)ts {
  // Runs on imageQueue — already serialized, no extra locking needed.
  CVPixelBufferLockBaseAddress(pixelBuffer, kCVPixelBufferLock_ReadOnly);

  const size_t width      = CVPixelBufferGetWidth(pixelBuffer);
  const size_t height     = CVPixelBufferGetHeight(pixelBuffer);
  const size_t bytesPerRow = CVPixelBufferGetBytesPerRow(pixelBuffer);
  void *baseAddr          = CVPixelBufferGetBaseAddress(pixelBuffer);

  CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();
  // kCVPixelFormatType_32BGRA → kCGBitmapByteOrder32Little | kCGImageAlphaNoneSkipFirst
  CGContextRef ctx = CGBitmapContextCreate(
      baseAddr, width, height, 8, bytesPerRow, colorSpace,
      kCGBitmapByteOrder32Little | kCGImageAlphaNoneSkipFirst);
  CGColorSpaceRelease(colorSpace);
  CGImageRef cgImage = ctx ? CGBitmapContextCreateImage(ctx) : nil;
  if (ctx) CGContextRelease(ctx);

  CVPixelBufferUnlockBaseAddress(pixelBuffer, kCVPixelBufferLock_ReadOnly);
  CVPixelBufferRelease(pixelBuffer);  // balances the retain in handlePanoFrame

  if (cgImage == nil) {
    NSLog(@"[SitewalkLive] savePano: CGImage creation failed at index %lu", (unsigned long)index);
    return;
  }

  NSURL *dir = _imageDirectory;
  if (dir == nil) {
    CGImageRelease(cgImage);
    return;
  }

  long ms = llround(ts * 1000.0);
  NSString *filename = [NSString stringWithFormat:@"pano_%04lu_%06ldms.jpg",
                        (unsigned long)index, ms];
  NSURL *fileURL = [dir URLByAppendingPathComponent:filename];

  NSError *writeError = nil;
  BOOL wrote = [Orbslam3OfflineProcessor writeJpegImage:cgImage
                                                   toURL:fileURL
                                                 quality:0.86
                                                   error:&writeError];
  CGImageRelease(cgImage);

  if (!wrote) {
    NSLog(@"[SitewalkLive] savePano: write failed at index %lu: %@",
          (unsigned long)index, writeError.localizedDescription);
    return;
  }

  if (![Orbslam3OfflineProcessor isReadableJpegAtURL:fileURL
                                                width:(int)width
                                               height:(int)height]) {
    NSLog(@"[SitewalkLive] savePano: readability check failed at index %lu", (unsigned long)index);
    [[NSFileManager defaultManager] removeItemAtURL:fileURL error:nil];
    return;
  }

  [_imageSamples addObject:@{
    @"path":       fileURL.path,
    @"timestamp":  @(ts),
    @"width":      @(width),
    @"height":     @(height),
    @"projection": @"equirectangular"
  }];
  NSLog(@"[SitewalkLive] savePano: saved image %lu at %.2fs → %@",
        (unsigned long)index, ts, filename);
}

// ── Helpers ───────────────────────────────────────────────────────────────────

- (nullable NSURL *)makeImageDirectoryForCaptureId:(NSString *)captureId {
  NSError *err = nil;
  NSURL *base = [[NSFileManager defaultManager]
      URLForDirectory:NSDocumentDirectory
             inDomain:NSUserDomainMask
    appropriateForURL:nil
               create:YES
                error:&err];
  if (base == nil) return nil;

  NSString *safeId = [captureId
      stringByReplacingOccurrencesOfString:@"[^A-Za-z0-9._-]"
                                withString:@"_"
                                   options:NSRegularExpressionSearch
                                     range:NSMakeRange(0, captureId.length)];
  NSURL *dir = [[[[base URLByAppendingPathComponent:@"Downloads" isDirectory:YES]
                        URLByAppendingPathComponent:@"Sitewalk"  isDirectory:YES]
                        URLByAppendingPathComponent:@"Captures"  isDirectory:YES]
                        URLByAppendingPathComponent:safeId        isDirectory:YES];
  dir = [dir URLByAppendingPathComponent:@"Images" isDirectory:YES];

  if (![[NSFileManager defaultManager] createDirectoryAtURL:dir
                                withIntermediateDirectories:YES
                                                 attributes:nil
                                                      error:&err]) {
    NSLog(@"[SitewalkLive] makeImageDir failed: %@", err.localizedDescription);
    return nil;
  }
  return dir;
}

- (void)notifyFlutter:(NSString *)method arguments:(id)arguments {
  dispatch_async(dispatch_get_main_queue(), ^{
    [self.channel invokeMethod:method arguments:arguments];
  });
}

@end

#endif  // __has_include(<INSCameraSDK/INSCameraSDK.h>)
