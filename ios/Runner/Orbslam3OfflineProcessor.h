#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface Orbslam3OfflineProcessor : NSObject

+ (BOOL)isBackendAvailable;
+ (NSString *)backendStatus;

- (nullable NSDictionary *)processVideoAtPath:(NSString *)videoPath
                                    captureId:(NSString *)captureId
                                     settings:(nullable NSString *)settingsPath
                                   vocabulary:(nullable NSString *)vocabularyPath
                                          fps:(double)fps
                                        error:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
