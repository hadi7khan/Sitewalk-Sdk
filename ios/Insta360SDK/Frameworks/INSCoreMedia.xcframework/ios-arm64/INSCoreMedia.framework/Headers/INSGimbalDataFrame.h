#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSMediaEuler.h>

NS_ASSUME_NONNULL_BEGIN

/// 虚拟云台每一帧的数据结构，用于虚拟云台的 step3 改造
/// https://arashivision.feishu.cn/wiki/G8CawY4fvi0hXek29ixcGbHunpf
@interface INSGimbalDataFrame : NSObject

@property (nonatomic, nullable) INSMediaEuler *euler;
@property (nonatomic, assign) CGFloat xFov;
@property (nonatomic, assign) CGFloat yFov;
@property (nonatomic, assign) CGFloat distance;
@property (nonatomic, assign) double timestamp;
@property (nonatomic, assign) NSInteger gimbalType;

- (instancetype)initWithEuler:(INSMediaEuler *)euler
                     timestamp:(double)timestamp
                          xFov:(CGFloat)xFov
                          yFov:(CGFloat)yFov
                      distance:(CGFloat)distance
                    gimbalType:(NSInteger)gimbalType;
@end

NS_ASSUME_NONNULL_END
