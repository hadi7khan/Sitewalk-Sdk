#import <Foundation/Foundation.h>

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

@end

NS_ASSUME_NONNULL_END
