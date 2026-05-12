//
//  INSStabilizerExtension.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/9/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAsset.h"

NS_ASSUME_NONNULL_BEGIN

@class INSBulletTimeMotion;
@class INSBulletTimePeriod;
@class INSGaitStateMotion;
@class INSCameraFlipMotion;
@class INSGaitStateMotion;
@class INSSequenceStabilizer;
@class INSVideoAsset;

@interface INSStabilizerExtension : NSObject

#if !CONFIG_SDK

/// 获取bullet time时间段的检测器
+ (nullable INSBulletTimePeriod *)bulletTimePeriodWithAsset:(INSAsset *)videoAsset;

/// 构造INSBulletTimeMotion，用来计算bullet时间结束时间点
+ (nullable INSBulletTimeMotion *)bulletTimeMotionWithAsset:(INSAsset *)videoAsset;

/// 以自拍杆为轴甩动、跳起动作
+ (nullable INSCameraFlipMotion *)cameraFlipMotionAsset:(INSAsset *)videoAsset;

/// 步态识别(走路、骑行、跑步、开车)
+ (nullable INSGaitStateMotion *)gaitStateMotionWithAsset:(INSAsset *)videoAsset;


//+ (nullable INSBulletTimeMotion *)bulletTimeMotionWithStabilizer:(INSSequenceStabilizer *)stabilizer;
//+ (nullable INSBulletTimePeriod *)bulletTimePeriodWithStabilizer:(INSSequenceStabilizer *)stabilizer;
//+ (nullable INSCameraFlipMotion *)cameraFlipMotionWithStabilizer:(INSSequenceStabilizer *)stabilizer;
//+ (nullable INSGaitStateMotion *)gaitStateMotionWithStabilizer:(INSSequenceStabilizer *)stabilizer;

#endif


@end

NS_ASSUME_NONNULL_END
