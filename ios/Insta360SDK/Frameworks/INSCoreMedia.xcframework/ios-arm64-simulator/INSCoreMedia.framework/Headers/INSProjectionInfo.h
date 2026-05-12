//
//  INSProjectionInfo.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/6/30.
//  Copyright © 2017年 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@class INSMediaEuler, PBProjectionInfo;

@interface INSProjectionInfo : NSObject<NSCopying, NSSecureCoding>

@property (nonatomic) float xFov;//180
@property (nonatomic) float yFov;//180
@property (nonatomic) float distance;//0-800
@property (nonatomic) float preRoll;//注意，这里转角度
@property (nonatomic) float aspect;
@property (nonatomic) GLKQuaternion orientation;
@property (nonatomic) float modelAlpha;
//@property (nonatomic) float yaw;
//@property (nonatomic) float pitch;

- (instancetype)init;

- (instancetype)initWithXFov:(float)xFov distance:(float)distance aspect:(float)aspect;

- (INSProjectionInfo*)copyValue;
/// 用户指定正确的aspect来进行配置
-(float)getxFovByAspect:(float)aspect;

- (NSString*) toString;

// 返回对应的欧拉角，主要是云导出时使用，**弧度**
- (INSMediaEuler *) getEulerAngle;

- (void)resetOrientationWithYaw:(float)yaw pitch:(float)pitch roll:(float)roll;

/// 转换为PB对象
- (PBProjectionInfo *)convertPBObjct;

/// 从PB对象创建实例
+ (nullable instancetype)projectionInfoWithPBObjct:(PBProjectionInfo *)pbProjection;

@end

NS_ASSUME_NONNULL_END
