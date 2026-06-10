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

// ── Quaternion helpers ────────────────────────────────────────────────────────

// Rotate vector (vx,vy,vz) by unit quaternion (qw,qx,qy,qz): v' = q⊗v⊗q⁻¹.
static void SWRotateVecByQuat(double qw, double qx, double qy, double qz,
                               double vx, double vy, double vz,
                               double *rx, double *ry, double *rz) {
    // p = q ⊗ (0,vx,vy,vz)
    double pw = -qx*vx - qy*vy - qz*vz;
    double px =  qw*vx + qy*vz - qz*vy;
    double py =  qw*vy - qx*vz + qz*vx;
    double pz =  qw*vz + qx*vy - qy*vx;
    // result = p ⊗ (qw,-qx,-qy,-qz)
    *rx = -pw*qx + px*qw - py*qz + pz*qy;
    *ry = -pw*qy + px*qz + py*qw - pz*qx;
    *rz = -pw*qz - px*qy + py*qx + pz*qw;
}

// Quaternion product: r = a ⊗ b.
static void SWMultQuat(double aw, double ax, double ay, double az,
                        double bw, double bx, double by, double bz,
                        double *rw, double *rx, double *ry, double *rz) {
    *rw = aw*bw - ax*bx - ay*by - az*bz;
    *rx = aw*bx + ax*bw + ay*bz - az*by;
    *ry = aw*by - ax*bz + ay*bw + az*bx;
    *rz = aw*bz + ax*by - ay*bx + az*bw;
}

// ── Constants ────────────────────────────────────────────────────────────────

static const int    SLAMFisheyeInputSize      = 640;    // target crop/resize
static const double SLAMSampleHz              = 10.0;   // SLAM frame rate cap
static const double SLAMImageTriggerDistance  = 0.45;   // SLAM units
static const int    SLAMPanoOutputWidth       = 4096;
static const int    SLAMPanoOutputHeight      = 2048;
static const double SLAMDualFisheyeAspect     = 1.9;    // width/height threshold
static const NSTimeInterval SLAMImageMinInterval = 4.0;
static const NSTimeInterval SLAMImageFallbackInterval = 8.0; // capture image every N seconds even if SLAM distance is small
static const NSUInteger SLAMScaleJumpWarmupPoseCount = 30;
static const NSUInteger SLAMScaleJumpMedianWindow     = 30;
static const double SLAMScaleJumpRatioThreshold       = 6.0;
static const NSUInteger SLAMInitQualityMinPoseCount   = 35;
static const NSUInteger SLAMInitQualityMaxPoseCount   = 80;
static const double SLAMInitQualityMinDistance        = 0.35;
static const double SLAMInitQualityMinChord           = 0.20;
static const NSUInteger SLAMInitQualityMaxResetCount  = 3;
static const NSUInteger SLAMMinSegmentPoseCount       = 20;

static double SWSortedMedian(NSMutableArray<NSNumber *> *values) {
  if (values.count == 0) return 0.0;
  [values sortUsingSelector:@selector(compare:)];
  NSUInteger mid = values.count / 2;
  if ((values.count % 2) == 1) {
    return values[mid].doubleValue;
  }
  return 0.5 * (values[mid - 1].doubleValue + values[mid].doubleValue);
}

static NSArray<NSDictionary *> *SWTrajectoryByRemovingScaleJumps(
    NSArray<NSDictionary *> *trajectory,
    NSUInteger *jumpCount) {
  if (jumpCount != nil) *jumpCount = 0;
  if (trajectory.count < SLAMScaleJumpWarmupPoseCount + 3) {
    return trajectory;
  }

  NSMutableArray<NSDictionary *> *repaired =
      [NSMutableArray arrayWithCapacity:trajectory.count];
  [repaired addObject:trajectory.firstObject];

  double offX = 0.0, offY = 0.0, offZ = 0.0;
  NSMutableArray<NSNumber *> *recentSteps = [NSMutableArray array];

  for (NSUInteger i = 1; i < trajectory.count; i++) {
    NSDictionary *prevRaw = trajectory[i - 1];
    NSDictionary *currRaw = trajectory[i];
    double dx = [currRaw[@"tx"] doubleValue] - [prevRaw[@"tx"] doubleValue];
    double dy = [currRaw[@"ty"] doubleValue] - [prevRaw[@"ty"] doubleValue];
    double dz = [currRaw[@"tz"] doubleValue] - [prevRaw[@"tz"] doubleValue];
    double step = sqrt(dx*dx + dy*dy + dz*dz);

    NSMutableArray<NSNumber *> *window = [recentSteps mutableCopy];
    double median = SWSortedMedian(window);
    BOOL isJump = (i >= SLAMScaleJumpWarmupPoseCount &&
                   recentSteps.count >= MIN((NSUInteger)10, SLAMScaleJumpMedianWindow) &&
                   median > 1e-6 &&
                   isfinite(step) &&
                   step > median * SLAMScaleJumpRatioThreshold);

    if (isJump) {
      double scale = median / MAX(step, 1e-9);
      offX += dx * (1.0 - scale);
      offY += dy * (1.0 - scale);
      offZ += dz * (1.0 - scale);
      if (jumpCount != nil) *jumpCount += 1;
      NSLog(@"[SitewalkLive] repaired scale jump at pose %lu: step=%.4f median=%.4f ratio=%.1fx",
            (unsigned long)i, step, median, step / median);
      step = median;
    }

    NSMutableDictionary *point = [currRaw mutableCopy];
    point[@"tx"] = @([currRaw[@"tx"] doubleValue] - offX);
    point[@"ty"] = @([currRaw[@"ty"] doubleValue] - offY);
    point[@"tz"] = @([currRaw[@"tz"] doubleValue] - offZ);
    [repaired addObject:point];

    if (isfinite(step) && step > 1e-9) {
      [recentSteps addObject:@(step)];
      if (recentSteps.count > SLAMScaleJumpMedianWindow) {
        [recentSteps removeObjectAtIndex:0];
      }
    }
  }

  return repaired;
}

static double SWTrajectoryDistance(NSArray<NSDictionary *> *trajectory) {
  if (trajectory.count < 2) return 0.0;
  double total = 0.0;
  for (NSUInteger i = 1; i < trajectory.count; i++) {
    NSDictionary *a = trajectory[i - 1];
    NSDictionary *b = trajectory[i];
    double dx = [b[@"tx"] doubleValue] - [a[@"tx"] doubleValue];
    double dy = [b[@"ty"] doubleValue] - [a[@"ty"] doubleValue];
    double dz = [b[@"tz"] doubleValue] - [a[@"tz"] doubleValue];
    double step = sqrt(dx*dx + dy*dy + dz*dz);
    if (isfinite(step)) total += step;
  }
  return total;
}

static double SWTrajectoryChord(NSArray<NSDictionary *> *trajectory) {
  if (trajectory.count < 2) return 0.0;
  NSDictionary *a = trajectory.firstObject;
  NSDictionary *b = trajectory.lastObject;
  double dx = [b[@"tx"] doubleValue] - [a[@"tx"] doubleValue];
  double dy = [b[@"ty"] doubleValue] - [a[@"ty"] doubleValue];
  double dz = [b[@"tz"] doubleValue] - [a[@"tz"] doubleValue];
  double chord = sqrt(dx*dx + dy*dy + dz*dz);
  return isfinite(chord) ? chord : 0.0;
}

static NSUInteger SWSegmentId(NSDictionary *point) {
  NSNumber *segment = point[@"segment"];
  return [segment isKindOfClass:NSNumber.class] ? segment.unsignedIntegerValue : 0;
}

static NSArray<NSDictionary *> *SWBestTrajectorySegment(
    NSArray<NSDictionary *> *trajectory,
    NSUInteger *segmentId,
    NSUInteger *segmentCount) {
  if (segmentId != nil) *segmentId = 0;
  if (segmentCount != nil) *segmentCount = 0;
  if (trajectory.count == 0) return @[];

  NSMutableDictionary<NSNumber *, NSMutableArray<NSDictionary *> *> *segments =
      [NSMutableDictionary dictionary];
  for (NSDictionary *point in trajectory) {
    NSNumber *key = @(SWSegmentId(point));
    NSMutableArray<NSDictionary *> *bucket = segments[key];
    if (bucket == nil) {
      bucket = [NSMutableArray array];
      segments[key] = bucket;
    }
    [bucket addObject:point];
  }
  if (segmentCount != nil) *segmentCount = segments.count;
  if (segments.count <= 1) return trajectory;

  NSNumber *bestKey = nil;
  NSArray<NSDictionary *> *best = @[];
  double bestDistance = -1.0;
  for (NSNumber *key in segments) {
    NSArray<NSDictionary *> *candidate = segments[key];
    if (candidate.count < SLAMMinSegmentPoseCount) continue;
    double distance = SWTrajectoryDistance(candidate);
    if (distance > bestDistance) {
      bestDistance = distance;
      bestKey = key;
      best = candidate;
    }
  }

  if (best.count == 0) {
    for (NSNumber *key in segments) {
      NSArray<NSDictionary *> *candidate = segments[key];
      if (candidate.count > best.count) {
        bestKey = key;
        best = candidate;
      }
    }
  }

  if (segmentId != nil) *segmentId = bestKey.unsignedIntegerValue;
  return best;
}

static NSArray<NSDictionary *> *SWImageSamplesForTrajectorySegment(
    NSArray<NSDictionary *> *imageSamples,
    NSArray<NSDictionary *> *trajectory) {
  if (imageSamples.count == 0 || trajectory.count == 0) return @[];
  double minTs = DBL_MAX;
  double maxTs = -DBL_MAX;
  for (NSDictionary *point in trajectory) {
    double ts = [point[@"timestamp"] doubleValue];
    if (isfinite(ts)) {
      minTs = MIN(minTs, ts);
      maxTs = MAX(maxTs, ts);
    }
  }
  if (minTs == DBL_MAX || maxTs == -DBL_MAX) return imageSamples;

  NSMutableArray<NSDictionary *> *filtered = [NSMutableArray array];
  for (NSDictionary *sample in imageSamples) {
    double ts = [sample[@"timestamp"] doubleValue];
    if (isfinite(ts) && ts >= minTs - 0.5 && ts <= maxTs + 0.5) {
      [filtered addObject:sample];
    }
  }
  return filtered.count > 0 ? filtered : imageSamples;
}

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
@property (nonatomic, assign) NSTimeInterval firstFisheyeTimestamp;
@property (nonatomic, assign) BOOL hasFirstFisheyeTimestamp;
@property (nonatomic, assign) NSTimeInterval firstPanoTimestamp;
@property (nonatomic, assign) BOOL hasFirstPanoTimestamp;
@property (nonatomic, assign) NSTimeInterval latestSlamTimestamp;
@property (nonatomic, assign) NSUInteger totalFramesFed;
@property (nonatomic, assign) NSUInteger totalFramesTracked;
@property (nonatomic, assign) NSUInteger bridgeEventCount;
@property (nonatomic, assign) NSUInteger currentMapSegmentId;
@property (nonatomic, assign) NSUInteger initQualityResetCount;
@property (nonatomic, assign) BOOL initQualityAccepted;
@property (nonatomic, copy) NSString *trajectoryQuality;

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

// Consecutive tracking-failure counter — used to detect SLAM map re-initialization.
// When SLAM loses tracking and creates a new map it returns NO for ~2-5 seconds
// (RECENTLY_LOST + new map initialization) before returning YES again in the new
// coordinate frame. A long gap (>15 frames at 10fps ≈ 1.5s) signals a new map.
@property (nonatomic, assign) NSUInteger consecutiveTrackingFailures;

// Last successfully tracked quaternion (R_wc from the wrapper; used to compute
// the bridge rotation when a new SLAM map is detected).
@property (nonatomic, assign) double lastQx, lastQy, lastQz, lastQw;

// Trajectory bridging across SLAM map changes.
// When SLAM creates a new map, instead of discarding the old trajectory we
// stitch the new-map poses back onto the last known position:
//   finalPos = bridgeTx + rotate(rawPos − bridgeOriginTx, bridgeRotQ)
// where bridgeRotQ = q3_last ⊗ conj(q4_first) transforms deltas from the new
// map's coordinate frame to the previous one.  Multiple map changes compose
// naturally: bridgeRotQ accumulates as old ⊗ new each time.
@property (nonatomic, assign) BOOL   hasBridge;
@property (nonatomic, assign) BOOL   bridgeOriginSet;
@property (nonatomic, assign) double bridgeTx, bridgeTy, bridgeTz;
@property (nonatomic, assign) double bridgeOriginTx, bridgeOriginTy, bridgeOriginTz;
// Accumulated bridge rotation quaternion (identity until first map change).
@property (nonatomic, assign) double bridgeRotQw, bridgeRotQx, bridgeRotQy, bridgeRotQz;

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
    // initWithBlock: (not initWithTarget:self) avoids a strong retain of self so the
    // thread can be kept alive across multiple walks without a retain cycle.
    _slamComputeThread = [self _makeSlamComputeThread];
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
  // Restart the compute thread if it was cancelled or has exited (e.g. after a previous stop).
  if (_slamComputeThread.isCancelled || !_slamComputeThread.isExecuting) {
    _slamComputeThread = [self _makeSlamComputeThread];
    [_slamComputeThread start];
  }

  [_offlineProcessor resetForNewCapture];

  _captureId                    = [captureId copy];
  _startedAt                    = CACurrentMediaTime();
  _nextSampleTimestamp          = 0.0;
  _firstFisheyeTimestamp        = 0.0;
  _hasFirstFisheyeTimestamp     = NO;
  _firstPanoTimestamp           = 0.0;
  _hasFirstPanoTimestamp        = NO;
  _latestSlamTimestamp          = 0.0;
  _hasLastPoint                 = NO;
  _lastTx = _lastTy = _lastTz   = 0.0;
  _lastQx = _lastQy = _lastQz   = 0.0; _lastQw = 1.0;
  _distanceSinceLastImage       = 0.0;
  _imageIndex                   = 0;
  _lastStatusAt                 = 0.0;
  _lastImageCaptureAt           = 0.0;
  _consecutiveTrackingFailures  = 0;
  _totalFramesFed               = 0;
  _totalFramesTracked           = 0;
  _bridgeEventCount             = 0;
  _currentMapSegmentId          = 0;
  _initQualityResetCount        = 0;
  _initQualityAccepted          = NO;
  _trajectoryQuality            = @"initializing";
  _didLogFrameDimensions        = NO;
  _pendingImageCapture.store(false);
  // Bridge state: reset for a new walk.
  _hasBridge         = NO;
  _bridgeOriginSet   = NO;
  _bridgeTx = _bridgeTy = _bridgeTz = 0.0;
  _bridgeOriginTx = _bridgeOriginTy = _bridgeOriginTz = 0.0;
  _bridgeRotQw = 1.0; _bridgeRotQx = _bridgeRotQy = _bridgeRotQz = 0.0;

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

- (NSThread *)_makeSlamComputeThread {
  NSThread *t = [[NSThread alloc] initWithBlock:^{
    NSRunLoop *loop = [NSRunLoop currentRunLoop];
    [loop addPort:[NSMachPort port] forMode:NSDefaultRunLoopMode];
    while (![NSThread currentThread].isCancelled) {
      [loop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.5]];
    }
  }];
  t.stackSize = 8 * 1024 * 1024;
  t.qualityOfService = NSQualityOfServiceUtility;
  t.name = @"sitewalk.slam.compute";
  return t;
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

- (void)_resetCompressedLiveMapWithDistance:(double)distance
                                      chord:(double)chord {
  _initQualityResetCount++;
  NSLog(@"[SitewalkLive] rejected compressed init map %lu/%lu: distance=%.4f chord=%.4f poses=%lu",
        (unsigned long)_initQualityResetCount,
        (unsigned long)SLAMInitQualityMaxResetCount,
        distance, chord, (unsigned long)_trajectory.count);

  [_offlineProcessor resetForNewCapture];

  [_trajectory removeAllObjects];
  [_imageSamples removeAllObjects];
  _imageIndex = 0;
  _hasLastPoint = NO;
  _lastTx = _lastTy = _lastTz = 0.0;
  _lastQx = _lastQy = _lastQz = 0.0; _lastQw = 1.0;
  _distanceSinceLastImage = 0.0;
  _lastImageCaptureAt = 0.0;
  _consecutiveTrackingFailures = 0;
  _currentMapSegmentId = 0;
  _hasBridge = NO;
  _bridgeOriginSet = NO;
  _bridgeTx = _bridgeTy = _bridgeTz = 0.0;
  _bridgeOriginTx = _bridgeOriginTy = _bridgeOriginTz = 0.0;
  _bridgeRotQw = 1.0; _bridgeRotQx = _bridgeRotQy = _bridgeRotQz = 0.0;
  _trajectoryQuality = @"reinitializing";
  _pendingImageCapture.store(false, std::memory_order_release);

  [self notifyFlutter:@"onTrajectoryPoint"
            arguments:@{@"status": @"Keep walking... stabilizing SLAM scale"}];
}

- (BOOL)_validateLiveInitializationAtTimestamp:(NSTimeInterval)timestamp {
  if (_initQualityAccepted || _trajectory.count < SLAMInitQualityMinPoseCount) {
    return YES;
  }

  double distance = SWTrajectoryDistance(_trajectory);
  double chord = SWTrajectoryChord(_trajectory);
  BOOL hasUsableBaseline = (distance >= SLAMInitQualityMinDistance ||
                            chord >= SLAMInitQualityMinChord);
  if (hasUsableBaseline) {
    _initQualityAccepted = YES;
    _trajectoryQuality = @"good";
    NSLog(@"[SitewalkLive] accepted live init: distance=%.4f chord=%.4f poses=%lu resets=%lu",
          distance, chord, (unsigned long)_trajectory.count,
          (unsigned long)_initQualityResetCount);
    [self notifyFlutter:@"onTrajectoryPoint"
              arguments:@{@"status": @"Tracking path..."}];
    return YES;
  }

  BOOL shouldReset = (_trajectory.count >= SLAMInitQualityMaxPoseCount ||
                      timestamp >= 8.0);
  if (shouldReset && _initQualityResetCount < SLAMInitQualityMaxResetCount) {
    [self _resetCompressedLiveMapWithDistance:distance chord:chord];
    return NO;
  }

  if (shouldReset) {
    _initQualityAccepted = YES;
    _trajectoryQuality = @"low_confidence";
    NSLog(@"[SitewalkLive] accepting low-confidence live init after %lu reset(s): "
          @"distance=%.4f chord=%.4f poses=%lu",
          (unsigned long)_initQualityResetCount,
          distance, chord, (unsigned long)_trajectory.count);
    [self notifyFlutter:@"onTrajectoryPoint"
              arguments:@{@"status": @"Tracking path... low confidence"}];
  }
  return YES;
}

- (NSDictionary *)stop {
  _isRunning.store(false);

  // Drain any in-flight SLAM frame (dispatch_sync waits for handleFisheyeFrame:,
  // which itself blocks via waitUntilDone:YES until _executeSlamJob: finishes).
  dispatch_sync(_slamQueue, ^{});
  // Do NOT cancel _slamComputeThread here — it is reused across walks.
  // It is cancelled only when the processor is truly shut down (shutdown method or dealloc).

  dispatch_sync(_imageQueue, ^{
    // Release the retained pano buffer now that the queue is drained.
    if (_latestPanoBuffer) {
      CVPixelBufferRelease(_latestPanoBuffer);
      _latestPanoBuffer = nil;
    }
  });

  // Safe to read trajectory and imageSamples — no more concurrent writers.
  NSUInteger fed     = _totalFramesFed;
  NSUInteger tracked = _totalFramesTracked;
  NSUInteger bridges = _bridgeEventCount;
  double trackPct = fed > 0 ? (100.0 * tracked / fed) : 0.0;
  NSLog(@"[SitewalkLive] walk summary: %lu/%lu frames tracked (%.0f%%), %lu bridge event(s), %lu trajectory poses",
        (unsigned long)tracked, (unsigned long)fed, trackPct,
        (unsigned long)bridges, (unsigned long)_trajectory.count);

  // Trajectory geometry diagnostics — helps identify whether SLAM poses are
  // sensible (small tight cluster = bad init; spread across all 3 axes equally = drift).
  if (_trajectory.count >= 2) {
    double minTx=DBL_MAX, maxTx=-DBL_MAX;
    double minTy=DBL_MAX, maxTy=-DBL_MAX;
    double minTz=DBL_MAX, maxTz=-DBL_MAX;
    double mTx=0, mTy=0, mTz=0;
    for (NSDictionary *p in _trajectory) {
      double x=[p[@"tx"] doubleValue], y=[p[@"ty"] doubleValue], z=[p[@"tz"] doubleValue];
      if(x<minTx)minTx=x; if(x>maxTx)maxTx=x;
      if(y<minTy)minTy=y; if(y>maxTy)maxTy=y;
      if(z<minTz)minTz=z; if(z>maxTz)maxTz=z;
      mTx+=x; mTy+=y; mTz+=z;
    }
    NSUInteger n = _trajectory.count;
    mTx/=n; mTy/=n; mTz/=n;
    double vTx=0, vTy=0, vTz=0;
    for (NSDictionary *p in _trajectory) {
      double dx=[p[@"tx"] doubleValue]-mTx, dy=[p[@"ty"] doubleValue]-mTy, dz=[p[@"tz"] doubleValue]-mTz;
      vTx+=dx*dx; vTy+=dy*dy; vTz+=dz*dz;
    }
    vTx/=n; vTy/=n; vTz/=n;
    NSLog(@"[SitewalkLive] trajectory bbox: tx[%.4f..%.4f] ty[%.4f..%.4f] tz[%.4f..%.4f]",
          minTx,maxTx, minTy,maxTy, minTz,maxTz);
    NSLog(@"[SitewalkLive] trajectory variance: tx=%.6f ty=%.6f tz=%.6f (dominant axis = walk direction)",
          vTx, vTy, vTz);
    // First and last 3 poses to sanity-check pose smoothness.
    NSArray *first3 = [_trajectory subarrayWithRange:NSMakeRange(0, MIN(3, n))];
    NSArray *last3  = [_trajectory subarrayWithRange:NSMakeRange(n - MIN(3, n), MIN(3, n))];
    for (NSDictionary *p in first3) {
      NSLog(@"[SitewalkLive]   first: tx=%.4f ty=%.4f tz=%.4f", [p[@"tx"]doubleValue],[p[@"ty"]doubleValue],[p[@"tz"]doubleValue]);
    }
    for (NSDictionary *p in last3) {
      NSLog(@"[SitewalkLive]   last:  tx=%.4f ty=%.4f tz=%.4f", [p[@"tx"]doubleValue],[p[@"ty"]doubleValue],[p[@"tz"]doubleValue]);
    }

    // Step-distance statistics: a max/mean ratio > 5× signals a scale jump.
    // The pose index tells you WHERE in the walk the jump occurred.
    {
      double stepTotal = 0, stepMax = 0, stepMin = DBL_MAX;
      NSUInteger stepMaxIdx = 0;
      for (NSUInteger i = 1; i < n; i++) {
        NSDictionary *prev = _trajectory[i - 1], *curr = _trajectory[i];
        double dx = [curr[@"tx"] doubleValue] - [prev[@"tx"] doubleValue];
        double dy = [curr[@"ty"] doubleValue] - [prev[@"ty"] doubleValue];
        double dz = [curr[@"tz"] doubleValue] - [prev[@"tz"] doubleValue];
        double step = sqrt(dx*dx + dy*dy + dz*dz);
        if (isfinite(step)) {
          stepTotal += step;
          if (step > stepMax) { stepMax = step; stepMaxIdx = i; }
          if (step < stepMin) stepMin = step;
        }
      }
      double stepMean = stepTotal / (n - 1);
      NSLog(@"[SitewalkLive] step distances: mean=%.4f min=%.4f max=%.4f (%.1fx mean, at pose %lu/%lu)",
            stepMean, stepMin, stepMax,
            stepMean > 1e-9 ? stepMax / stepMean : 0.0,
            (unsigned long)stepMaxIdx, (unsigned long)n);
      if (stepMean < 0.001 && n >= 30) {
        NSLog(@"[SitewalkLive] WARNING: compressed scale (mean step=%.4f) — SLAM initialized "
              @"with near-zero baseline, probably from camera tremor during a pause. "
              @"Fix: start walking immediately when recording begins, no pause.", stepMean);
      } else if (stepMaxIdx >= 30 && stepMean > 1e-9 && stepMax / stepMean > 4.0) {
        NSLog(@"[SitewalkLive] WARNING: mid-walk scale jump %.1fx at pose %lu (~%.0fs) — "
              @"path shape likely distorted from that point. "
              @"Cause: scale correction at sharp turn, brief tracking loss, or featureless area.",
              stepMax / stepMean, (unsigned long)stepMaxIdx, (double)stepMaxIdx / 10.0);
      }
    }

    // Path linearity: max lateral deviation from the straight line start→end.
    // A value > 30% of chord length means the path has significant detours.
    {
      NSDictionary *pFirst = _trajectory.firstObject;
      NSDictionary *pLast  = _trajectory.lastObject;
      double cx = [pLast[@"tx"] doubleValue] - [pFirst[@"tx"] doubleValue];
      double cy = [pLast[@"ty"] doubleValue] - [pFirst[@"ty"] doubleValue];
      double cz = [pLast[@"tz"] doubleValue] - [pFirst[@"tz"] doubleValue];
      double chordLen = sqrt(cx*cx + cy*cy + cz*cz);
      if (chordLen > 1e-9) {
        double maxDev = 0;
        double invChord = 1.0 / chordLen;
        for (NSDictionary *p in _trajectory) {
          double px = [p[@"tx"] doubleValue] - [pFirst[@"tx"] doubleValue];
          double py = [p[@"ty"] doubleValue] - [pFirst[@"ty"] doubleValue];
          double pz = [p[@"tz"] doubleValue] - [pFirst[@"tz"] doubleValue];
          double proj = (px*cx + py*cy + pz*cz) * invChord;
          double perpSq = (px*px + py*py + pz*pz) - proj*proj;
          if (perpSq > 0 && sqrt(perpSq) > maxDev) maxDev = sqrt(perpSq);
        }
        NSLog(@"[SitewalkLive] path linearity: chord=%.4f maxLateralDev=%.4f (%.0f%% of chord)",
              chordLen, maxDev, 100.0 * maxDev / chordLen);
      }
    }
  }

  NSArray<NSDictionary *> *allTrajectory = [_trajectory copy];
  NSUInteger selectedSegmentId = 0;
  NSUInteger mapSegmentCount = 0;
  NSArray<NSDictionary *> *rawTrajectory =
      SWBestTrajectorySegment(allTrajectory, &selectedSegmentId, &mapSegmentCount);
  NSUInteger repairedScaleJumpCount = 0;
  NSArray<NSDictionary *> *trajectory =
      SWTrajectoryByRemovingScaleJumps(rawTrajectory, &repairedScaleJumpCount);
  NSArray<NSDictionary *> *allImageSamples = [_imageSamples copy];
  NSArray<NSDictionary *> *imageSamples =
      SWImageSamplesForTrajectorySegment(allImageSamples, trajectory);

  NSArray<NSString *> *imagePaths = [imageSamples valueForKey:@"path"];

  // Skip the first 30 poses (3 s at 10 fps) — ORB-SLAM3 monocular runs its first
  // local bundle adjustment after ~30 frames, which can cause a scale correction
  // that creates a visible kink at the start of the path.
  NSArray<NSDictionary *> *trajForCoords = trajectory;
  if (trajectory.count > 60) {
    trajForCoords = [trajectory subarrayWithRange:
                     NSMakeRange(30, trajectory.count - 30)];
  }

  // 7-frame moving-average smooth (half-width W=3, full window=7 at 10fps ≈ 0.7s).
  // Removes the visual kink caused by SLAM bundle-adjustment scale corrections
  // at turn points. Real turns last 1-2+ seconds so they are preserved.
  if (trajForCoords.count > 7) {
    const NSUInteger W = 3;
    NSMutableArray *smoothed = [NSMutableArray arrayWithCapacity:trajForCoords.count];
    NSUInteger last = trajForCoords.count - 1;
    for (NSUInteger i = 0; i <= last; i++) {
      NSUInteger lo = (i >= W) ? i - W : 0;
      NSUInteger hi = (i + W <= last) ? i + W : last;
      double stx = 0, sty = 0, stz = 0;
      NSUInteger cnt = hi - lo + 1;
      for (NSUInteger j = lo; j <= hi; j++) {
        stx += [trajForCoords[j][@"tx"] doubleValue];
        sty += [trajForCoords[j][@"ty"] doubleValue];
        stz += [trajForCoords[j][@"tz"] doubleValue];
      }
      [smoothed addObject:@{@"tx": @(stx/cnt), @"ty": @(sty/cnt), @"tz": @(stz/cnt)}];
    }
    trajForCoords = smoothed;
  }

  NSArray<NSDictionary *> *coordinates =
      [Orbslam3OfflineProcessor normalizedCoordinates:trajForCoords];

  NSTimeInterval endedAt = CACurrentMediaTime();
  double totalDistance   = [Orbslam3OfflineProcessor trajectoryDistance:trajectory];
  double rawDistance     = [Orbslam3OfflineProcessor trajectoryDistance:rawTrajectory];
  double allRawDistance  = [Orbslam3OfflineProcessor trajectoryDistance:allTrajectory];

  if (mapSegmentCount > 1) {
    _trajectoryQuality = @"segmented";
    NSLog(@"[SitewalkLive] selected map segment %lu/%lu with %lu/%lu poses "
          @"(segmentDistance=%.4f allDistance=%.4f)",
          (unsigned long)selectedSegmentId,
          (unsigned long)mapSegmentCount,
          (unsigned long)trajectory.count,
          (unsigned long)allTrajectory.count,
          totalDistance,
          allRawDistance);
  }

  NSMutableDictionary *metadata = [@{
    @"engine":              @"ORB-SLAM3 iOS live monocular",
    @"poseCount":           @(trajectory.count),
    @"trajectoryDistance":  @(totalDistance),
    @"rawTrajectoryDistance": @(rawDistance),
    @"allRawTrajectoryDistance": @(allRawDistance),
    @"scaleJumpRepairCount": @(repairedScaleJumpCount),
    @"trajectoryQuality":  _trajectoryQuality ?: @"unknown",
    @"mapSegmentCount": @(mapSegmentCount),
    @"selectedMapSegment": @(selectedSegmentId),
    @"allPoseCount": @(allTrajectory.count),
    @"initQualityResetCount": @(_initQualityResetCount),
    @"initQualityAccepted": @(_initQualityAccepted),
    @"imageCount":          @(imageSamples.count),
    @"imageExtractionMode": @"live_insta360_flat_pano",
    @"imageProjection":     @"equirectangular",
    @"imageSamplingMode":   @"distance",
    @"imageDistance":       @(SLAMImageTriggerDistance),
    @"imageMinIntervalSeconds": @(SLAMImageMinInterval)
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
  if (!_hasFirstFisheyeTimestamp) {
    _firstFisheyeTimestamp = timestamp;
    _hasFirstFisheyeTimestamp = YES;
  }
  NSTimeInterval slamTimestamp = MAX(0.0, timestamp - _firstFisheyeTimestamp);
  _latestSlamTimestamp = slamTimestamp;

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

  _totalFramesFed++;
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

      // The offline pipeline downsamples 2880→640 (4.5×), averaging ~20 raw pixels
      // per output pixel, which eliminates streaming compression noise naturally.
      // The live preview is only 1328→640 (2×), averaging ~4 pixels — compression
      // artifacts survive into the ORB feature map.
      // A σ=1.5 Gaussian pre-blur on the 1328×1328 crop simulates the additional
      // averaging of the larger offline downsample, giving cleaner, more stable
      // corners without changing the output resolution or YAML calibration.
      // firstLens is a read-only ROI; GaussianBlur writes to a new Mat.
      cv::Mat preBlurred;
      cv::GaussianBlur(firstLens, preBlurred, cv::Size(5, 5), 1.5);

      const int interp = (lensSize >= SLAMFisheyeInputSize) ? cv::INTER_AREA : cv::INTER_LANCZOS4;
      cv::resize(preBlurred, slamInput, cv::Size(SLAMFisheyeInputSize, SLAMFisheyeInputSize),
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
    job.timestamp = slamTimestamp;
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
    _totalFramesTracked++;
    // ORB-SLAM3 creates a new map after ~3×Camera.fps frames of RECENTLY_LOST
    // (≈30 frames at Camera.fps=10). New monocular maps do not share scale, so
    // do not bridge them into one path; mark a new segment and export the best
    // continuous segment at stop.
    if (_hasLastPoint && _consecutiveTrackingFailures > 31) {
      _bridgeEventCount++;
      _currentMapSegmentId++;
      _hasBridge = NO;
      _bridgeOriginSet = NO;
      _distanceSinceLastImage = 0.0;
      _hasLastPoint = NO;
      _trajectoryQuality = @"segmented";
      NSLog(@"[SitewalkLive] SLAM new map after %lu failures — starting segment %lu "
            @"after %lu poses; not bridging incompatible monocular maps",
            (unsigned long)_consecutiveTrackingFailures,
            (unsigned long)_currentMapSegmentId,
            (unsigned long)_trajectory.count);
    }
    _consecutiveTrackingFailures = 0;
    double finalTx = tx, finalTy = ty, finalTz = tz;

    NSDictionary *point = @{
      @"tx": @(finalTx), @"ty": @(finalTy), @"tz": @(finalTz),
      @"qx": @(qx), @"qy": @(qy), @"qz": @(qz), @"qw": @(qw),
      @"timestamp": @(slamTimestamp),
      @"segment": @(_currentMapSegmentId)
    };
    [_trajectory addObject:point];

    if (_hasLastPoint) {
      double dx = finalTx - _lastTx, dy = finalTy - _lastTy, dz = finalTz - _lastTz;
      double dist = sqrt(dx*dx + dy*dy + dz*dz);
      if (isfinite(dist)) _distanceSinceLastImage += dist;
    }
    _lastTx = finalTx; _lastTy = finalTy; _lastTz = finalTz;
    _lastQx = qx; _lastQy = qy; _lastQz = qz; _lastQw = qw;
    _hasLastPoint = YES;

    if (![self _validateLiveInitializationAtTimestamp:slamTimestamp]) {
      return;
    }

    // Trigger image by SLAM distance OR by elapsed time (time-based fallback
    // ensures images are captured even when monocular scale is very small).
    NSTimeInterval now = CACurrentMediaTime();
    const BOOL distanceTrigger = (_initQualityAccepted &&
                                  _distanceSinceLastImage >= SLAMImageTriggerDistance &&
                                  (_lastImageCaptureAt == 0 ||
                                   (now - _lastImageCaptureAt) >= SLAMImageMinInterval));
    const BOOL timeTrigger = (_initQualityAccepted &&
                              _lastImageCaptureAt > 0 &&
                              (now - _lastImageCaptureAt) >= SLAMImageFallbackInterval);
    const BOOL firstImageTrigger = (_initQualityAccepted &&
                                    _lastImageCaptureAt == 0 &&
                                    _trajectory.count >= 10);  // wait for initialization
    if (distanceTrigger || timeTrigger || firstImageTrigger) {
      _distanceSinceLastImage = 0.0;
      _lastImageCaptureAt = now;
      _pendingImageCapture.store(true, std::memory_order_release);
    }

    [self notifyFlutter:@"onTrajectoryPoint" arguments:point];
  } else {
    _consecutiveTrackingFailures++;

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
    if (_initQualityAccepted &&
        _lastImageCaptureAt > 0 &&
        (now - _lastImageCaptureAt) >= SLAMImageFallbackInterval) {
      _lastImageCaptureAt = now;
      _pendingImageCapture.store(true, std::memory_order_release);
    }
  }

  // Unconditional wall-clock fallback: ensures first image fires ~5s after walk
  // starts even if SLAM never initializes, and periodic images every N seconds.
  if (_isRunning.load()) {
    NSTimeInterval now2 = CACurrentMediaTime();
    if (_initQualityAccepted &&
        _lastImageCaptureAt == 0 && (now2 - _startedAt) >= 5.0) {
      _lastImageCaptureAt = now2;
      _pendingImageCapture.store(true, std::memory_order_release);
    } else if (_initQualityAccepted &&
               _lastImageCaptureAt > 0 &&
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
    if (!_hasFirstPanoTimestamp) {
      _firstPanoTimestamp = timestamp - _latestSlamTimestamp;
      _hasFirstPanoTimestamp = YES;
    }
    NSTimeInterval imageTimestamp = MAX(0.0, timestamp - _firstPanoTimestamp);
    // Retain for the async save; released inside savePanoBuffer.
    CVPixelBufferRetain(pixelBuffer);
    [self savePanoBuffer:pixelBuffer index:index timestamp:imageTimestamp];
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
