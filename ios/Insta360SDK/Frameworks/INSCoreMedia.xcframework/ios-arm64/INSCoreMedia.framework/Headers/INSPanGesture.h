//
//  INSPanGesture.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/6/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSInfo.h"
#import "INSCameraControlRes.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSPanGestureGyroMode) {
    INSPanGestureGyroModeX,
    INSPanGestureGyroModeInverseX,
    INSPanGestureGyroModeY,
    INSPanGestureGyroModeInverseY,
};

typedef NS_ENUM(NSInteger, INSPanGestureControlMode) {
    INSPanGestureControlModeWorld = 0,
    INSPanGestureControlModeGravityUp,
    INSPanGestureControlModeFullControll
};

@interface INSPanGestureInfoReq : NSObject

@property (nonatomic) bool enable;
@property (nonatomic) bool supportSurroundPitch;
@property (nonatomic) bool supportSurroundYaw;
@property (nonatomic) double minSlidingY;
@property (nonatomic) double maxSlidingY;
@property (nonatomic) double minSlidingX;
@property (nonatomic) double maxSlidingX;
/// 默认值是 INSPanGestureControlModeWorld和线上一样
@property (nonatomic) INSPanGestureControlMode controlMode;
@property (nonatomic) INSPanGestureGyroMode gyroMode;
@property (nonatomic, strong, nullable)INSSmoothInfo *smoothInfo;

@end


typedef NS_ENUM(NSInteger, INSPanGestureInstanceType) {
    INSPanGestureInstanceTypePanBegin,
    INSPanGestureInstanceTypePanInProgress,
    INSPanGestureInstanceTypePanEnd,
    INSPanGestureInstanceTypeInertialBegin,
    INSPanGestureInstanceTypeInertialEnd,
};


@interface INSPanGestureInstanceRes : NSObject

- (instancetype) init NS_UNAVAILABLE;
@property (nonatomic, readonly) INSPanGestureInstanceType type;
@property (nonatomic) float fov;
@property (nonatomic) float distance;
@property (nonatomic) int windowIndex;    // 窗口下标，-1表示主窗，[0, +00)表示画中画小窗
@property (nonatomic) INSCameraControlRes *cameraControlRes;

@end


NS_ASSUME_NONNULL_END
