//
//  INSMediaHighlight+Orientation2.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/12/18.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSMediaHighlight.h"
#import <GLKit/GLKit.h>
#import "INSExtraMetadata.h"

NS_ASSUME_NONNULL_BEGIN

@class INSStabilizer;
@class INSAsset;
@interface INSMediaHighlight (Orientation2)
-(GLKQuaternion)lens1FrontOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset;
-(GLKQuaternion)lens2FrontOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset;
-(GLKQuaternion)lensTopOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset;

+(GLKQuaternion)lens1FrontOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;
+(GLKQuaternion)lens2FrontOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;
+(GLKQuaternion)lensTopOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;
+(GLKQuaternion)lensBottomOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;
//当屏幕指向拍摄者时，相机机身的左侧
+(GLKQuaternion)lensLeftOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;
//当屏幕指向拍摄者时，相机机身的右侧
+(GLKQuaternion)lensRightOrientationWithStabilizer:(INSStabilizer*)stabilizer asset:(INSAsset*)asset timestamp:(double)timestamp;

/// 判断两个四元数，是否对应的orientation近似相等
/// @param quaternion1 param
/// @param quaternion2 param
/// @param precision precision in angle
+(BOOL)quaternion:(GLKQuaternion)quaternion1 isEqualTo:(GLKQuaternion)quaternion2 precision:(float)precision;

+(float)angleBetweenOrientation:(GLKQuaternion)orientation1 orientation:(GLKQuaternion)orientation2;
@end

NS_ASSUME_NONNULL_END
