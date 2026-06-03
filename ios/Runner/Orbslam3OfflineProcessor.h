#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>

NS_ASSUME_NONNULL_BEGIN

@interface Orbslam3OfflineProcessor : NSObject

+ (BOOL)isBackendAvailable;
+ (NSString *)backendStatus;

/// Shuts down the cached ORB-SLAM3 session and releases the vocabulary from memory.
/// Call when the processor is no longer needed (e.g. on app suspend or controller cleanup).
- (void)shutdown;

- (nullable NSDictionary *)processVideoAtPath:(NSString *)videoPath
                                    captureId:(NSString *)captureId
                                     settings:(nullable NSString *)settingsPath
                                   vocabulary:(nullable NSString *)vocabularyPath
                                          fps:(double)fps
                                     progress:(nullable void(^)(NSString *status))progress
                                        error:(NSError **)error;

// ── Live SLAM support ──────────────────────────────────────────────────────────

/// Asynchronously pre-loads the vocabulary + fisheye settings into the cached
/// session so the first live walk incurs no loading delay. Safe to call on
/// camera connect. The completion block fires on a background thread.
- (void)preloadVocabularyAsync:(nullable void(^)(BOOL ready, NSError *_Nullable error))completion;

/// Resets the SLAM map so a new live capture can begin without reloading the
/// vocabulary. The cached session must already be open.
- (void)resetForNewCapture;

/// Tracks one pre-processed monochrome frame. Returns YES if the session
/// produced a pose and fills the pose fields. Not re-entrant — caller must
/// serialize calls (e.g. from a single serial dispatch queue).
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
                    qw:(nullable double *)qw;

// ── Shared image utilities (used by Orbslam3LiveProcessor) ──────────────────

+ (BOOL)writeJpegImage:(CGImageRef)imageRef
                 toURL:(NSURL *)url
               quality:(CGFloat)quality
                 error:(NSError **)error;

+ (BOOL)isReadableJpegAtURL:(NSURL *)url width:(int)width height:(int)height;

+ (NSArray<NSDictionary *> *)normalizedCoordinates:(NSArray<NSDictionary *> *)samples;

+ (double)trajectoryDistance:(NSArray<NSDictionary *> *)samples;

@end

NS_ASSUME_NONNULL_END
