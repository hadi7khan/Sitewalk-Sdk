#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

// 视角检测的工具类
// quat1、quat2分别是app传入的两个时刻的四元数数据，返回两个四元数的差异值
// 返回值取值范围[0, 2]，两个四元数重合时=0，180度时=2
@interface INSStabilityUtils : NSObject

+ (double)getStabilityDiffQuat:(GLKQuaternion)quat1 quat2:(GLKQuaternion)quat2;

@end

NS_ASSUME_NONNULL_END

