//
//  INSAnimationRecorder.h
//  INSCoreMedia
//
//  Created by Mac on 2021/3/10.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSScreenRecorder.h"



NS_ASSUME_NONNULL_BEGIN

@class INSProjectionInfo;
@class INSMediaPos;
@class INSDisplay;
@class INSDisplayConfigManager;
@class INSGyroFilterRecorder, PBAnimationRecorder;
@protocol INSPlugableAnimation <NSObject>
@required

- (BOOL)serializable;

- (INSProjectionInfo *)fetchAnimatedProjection:(INSMediaPos*)mediaPos;

@optional

- (void)setDisplay:(INSDisplay *)display displayConfigManager:(INSDisplayConfigManager *)manager fovInterpCurve:(INSFovInterpCurveTool* _Nullable)fovInterpCurve;
- (void)setDisplay:(INSDisplay *)display displayConfigManager:(INSDisplayConfigManager *)manager;
- (void)setDisplay:(INSDisplay *)display;
- (void)resetProjectionInfoOffset:(INSProjectionInfoOffset *)offset;
- (BOOL)upgradeOldZdirectionEditData:(INSGyroFilterRecorder *)gyroRecorder;

- (void)adjustRecorderData:(INSProjectionInfo *)curProjectInfo mediaPos:(INSMediaPos *)curMediaPos;




///@brief app整体应用偏移到到所有recored值 用于app清零偏移或者是复制后整段应用偏移  ,是基于recorder偏移数据 非屏幕偏移数据
///@param incrementRealXFovDeg realFov 增量
///@param manager             映射工具
///@param display             当前屏幕的 display
- (void) resetIncrementRealXFovRecorderDeg:(double) incrementRealXFovRecorderDeg
              displayConfigManager:(INSDisplayConfigManager*)manager
                     ScreenDisplay:(INSDisplay*)display;




///@brief app调整pinch手势带来的偏移量 平台组会将cur和last fov/distance 换算成realXFov 再叠加偏移计算
///       ⚠️ 这个接口只会调整pinch手势的值 且会修改原始数据
///@param curProjectInfo 结束点的projectInfo
///@param lastProjectInfo 开始点的projectInfo
///@param manager             映射工具
///@param display             当前屏幕的 display
- (void) adjustFovDistanceWithProjectionInfo:(INSProjectionInfo*)curProjectInfo
                             lastProjectInfo:(INSProjectionInfo*)lastProjectInfo
                        displayConfigManager:(INSDisplayConfigManager*)manager
                               ScreenDisplay:(INSDisplay*)display
                                    mediaPos:(INSMediaPos*)mediaPos;

///@brief app调整pan手势带来的偏移量 平台组会计算cur和last yaw/roll/pitch的偏移量 再get数据的时候添加上这个偏移量
///         ⚠️ 这个接口只会调整pan手势的值 且不会修改原始数据
///@param curProjectInfo 结束点的projectInfo
///@param lastProjectInfo 开始点的projectInfo
- (void) adjustOrientationWithProjectionInfo:(INSProjectionInfo*)curProjectInfo
                             lastProjectInfo:(INSProjectionInfo*)lastProjectInfo;

/// @brief 获取手势叠加realXFov的偏移量 ， 该值会每次随着app的adjustpich手势累加 ,是基于recorder偏移数据 非屏幕偏移数据
- (double) getIncrementRealXFovRecorderDeg;

- (INSProjectionInfoOffset *)getPlugAnimationProjectionInfoOffset;
@end


@interface INSAnimationRecorder : INSScreenRecorder <NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic, readonly) BOOL serializable;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithAnimation:(id<INSPlugableAnimation >)animation startTimestamp:(double)startTimestamp endTimestamp:(double)endTimestamp;

@property (nonatomic, readonly) id <INSPlugableAnimation> animation;

- (id<INSPlugableAnimation>)getAnimation DEPRECATED_MSG_ATTRIBUTE("Please use readonly property");

- (void)setAnimation:(id<INSPlugableAnimation>)animation;

@property (nonatomic) double minStartTimestamp;

@property (nonatomic) double maxEndTimestamp;


- (void)convertSubclassToAnimationRecorder:(PBAnimationRecorder *)animationRecorder;

- (BOOL)setSubclassDataFromAnimationRecorder:(PBAnimationRecorder *)animationRecorder;

@end

NS_ASSUME_NONNULL_END
