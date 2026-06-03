#import <Foundation/Foundation.h>
#import <Flutter/Flutter.h>

// Only compile when the Insta360 Camera SDK is present.
#if __has_include(<INSCameraSDK/INSCameraSDK.h>)
#import <INSCameraSDK/INSCameraSDK.h>

@class Orbslam3OfflineProcessor;

NS_ASSUME_NONNULL_BEGIN

/// Live SLAM processor.
///
/// Attaches to an INSCameraMediaSession as the delegate for both an
/// INSCameraFishEyeOutput (SLAM tracking) and an INSCameraFlatPanoOutput
/// (distance-triggered 360° JPEG capture).
///
/// Usage:
///   1. Create the processor with a channel + the shared offline processor.
///   2. Plug fishEyeOutput and flatPanoOutput into your INSCameraMediaSession.
///   3. Start the media session.
///   4. Call -startWithCaptureId:settingsPath: to begin tracking.
///   5. Call -stop to finish — returns the trajectory + image payload.
@interface Orbslam3LiveProcessor : NSObject <INSCameraAVOutputDelegate>

/// The fisheye output to plug into the media session.
@property (nonatomic, readonly) INSCameraFishEyeOutput *fishEyeOutput;
/// The flat-pano output to plug into the media session.
@property (nonatomic, readonly) INSCameraFlatPanoOutput *flatPanoOutput;

- (instancetype)initWithChannel:(FlutterMethodChannel *)channel
                      processor:(Orbslam3OfflineProcessor *)processor NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

/// Prepares state for a new capture and begins emitting onTrajectoryPoint events.
- (void)startWithCaptureId:(NSString *)captureId
               settingsPath:(nullable NSString *)settingsPath;

/// Stops tracking, flushes pending image writes, and returns the payload dict.
/// The shape matches the offline SLAM payload:
///   captureId, source, startedAt, endedAt, trajectory, coordinates,
///   imagePaths, imageSamples, exportPath, metadata
- (NSDictionary *)stop;

@end

NS_ASSUME_NONNULL_END
#endif  // __has_include(<INSCameraSDK/INSCameraSDK.h>)
