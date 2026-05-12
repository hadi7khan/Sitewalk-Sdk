//
//  INSPointModel.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/6.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSMediaPos.h"
#import "INSProjectionInfo.h"

NS_ASSUME_NONNULL_BEGIN

@class INSDisplay;

/// 添加自定义属性之后，同时需要完善copy协议 !!!!
@interface INSPointDomainProperty : NSObject <NSCopying, NSMutableCopying>
/// @brief 球面点位置
/// 适用于打点
@property (nonatomic, assign) GLKVector3 spherePoint;
/// @brief 屏幕分辨率记录
@property (atomic, strong, nullable) INSDisplay *display;
/// 记录画框位置
@property (nonatomic, assign) CGRect box;
@end

/**
 * @brief point direction info
 *
 * 1. fov
 * 2. distance
 *
 * 3. eulerAngles
 * 4. quaternion
 */

@interface INSPointDirection : NSObject <NSCopying, NSMutableCopying>

@property (nonatomic, assign, readonly) float fov;
@property (nonatomic, assign, readonly) float distance;
@property (nonatomic, assign, readonly) float yaw;
@property (nonatomic, assign, readonly) float pitch;
@property (nonatomic, assign, readonly) float roll;
@property (nonatomic, assign, readonly) GLKQuaternion quaternion;

- (void)setFov:(float)fov;
- (void)setDistance:(float)distance;
- (void)setQuaternion:(GLKQuaternion)quaternion;

- (void)setYaw:(float)yaw pitch:(float)pitch roll:(float)roll;

- (void)setYaw:(float)yaw;
- (void)setPitch:(float)pitch;
- (void)setRoll:(float)roll;

@end


@interface INSPointModel : NSObject <NSCopying, NSMutableCopying>

/**
 * @brief point time info
 *
 */
@property (nonatomic, strong) INSMediaPos *timePos;

/**
 * @brief point direction info
 *
 */
@property (nonatomic, strong) INSPointDirection *pointDirection;

/**
 * @brief point extension info
 *
 */
@property (nonatomic, strong) INSPointDomainProperty *domainProperty;

@end
NS_ASSUME_NONNULL_END
