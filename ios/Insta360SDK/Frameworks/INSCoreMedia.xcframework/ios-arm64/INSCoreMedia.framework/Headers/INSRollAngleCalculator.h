//
//  INSRollAngleCalculator.h
//  INSCoreMedia
//
//  Created by zhou on 2025/7/3.
//  Copyright © 2025 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSRollAngleCalculator : NSObject

// 机外Sphere模型素材自由角度旋转ScaleRate
// contentAspect 视频实际内容的 宽高比
// rollDegree 旋转角度
+(float) calculateScaleRateWithContentAspect:(float) contentAspect rollDegree:(float) rollDegree;

@end
NS_ASSUME_NONNULL_END
