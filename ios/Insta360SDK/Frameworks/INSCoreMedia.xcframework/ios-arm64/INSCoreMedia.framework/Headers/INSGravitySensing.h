//
//  INSGravitySensing.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/6/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSInfo.h"

NS_ASSUME_NONNULL_BEGIN

/**
 是否可以分离陀螺仪垂直方向
 */
@interface INSSplitVerticalDirectionInfo : NSObject

@property (nonatomic) BOOL enable;
@property (nonatomic) float splitRatio; // 并不能等于滑块值，app对自由取景和录屏有不同的计算方法
@property (nonatomic) float targetPitchUp;
@property (nonatomic) float targetPitchDown;

@end

typedef INSSplitVerticalDirectionInfo INSSplitVerticalDirectionInfoReq;

typedef NS_ENUM(NSInteger, INSOrientationAdditionMode) {
    INSOrientationAdditionModeOverriding = 0,
    INSOrientationAdditionModeCombination = 1,
    INSOrientationAdditionModeOverridingV2 = 2,     // only permit gesture to change yaw and pitch
};

@interface INSGravitySensingInfo : NSObject

@property (nonatomic) bool enable;
@property (nonatomic) INSOrientationAdditionMode orientationAdditionMode;
@property (nonatomic) bool enableGyroRoll;
/**
 yaw转动方向切换的临界值
 默认为nil，表示360方向环形转动，
 设置为double类型的弧度时，表示转动超过此角度后，会重置yaw方向, 一般配置为小于M_PI
 */
@property (nonatomic, nullable) NSNumber *yawSwitchCriticalValue;
@property (nonatomic, strong, nullable)INSSmoothInfo * smoothInfo;
// 同时平滑手势
@property(nonatomic)bool alsoSmoothGesture;
@property (nonatomic) UIInterfaceOrientation currentUIInterfaceOrientation;

@end

typedef INSGravitySensingInfo INSGravitySensingInfoReq;


NS_ASSUME_NONNULL_END
