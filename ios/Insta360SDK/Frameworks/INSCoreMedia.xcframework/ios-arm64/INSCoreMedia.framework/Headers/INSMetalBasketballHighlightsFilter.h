//
//  INSMetalBasketballHighlightsFilter.h
//  INSCoreMedia
//
//  Created by FrozenAil on 2023/8/14.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSMetalFilter.h"
#import "INSiPhoneTrackInfoData.h"

NS_ASSUME_NONNULL_BEGIN

@protocol INSRenderModelUpdate;

@interface INSMetalBasketballHighlightsFilterConfiguration : NSObject

/// 是否开启缩放
@property (nonatomic) bool zoom_disable;

/// 是否竖屏（竖屏下不缩放）
@property (nonatomic) bool vertical;

/// 篮球坐标数组
@property (nonatomic) INSiPhoneTrackInfoData* ball;

/// 篮筐坐标数组
@property (nonatomic) INSiPhoneTrackInfoData* basket;

/// 视频原始宽度
@property (nonatomic) int src_width;

/// 视频原始高度
@property (nonatomic) int src_height;

/// 进球时间
@property (nonatomic) double goal_time;

/// 普通缩放（以篮筐为中心）时的缩放倍数，默认为 2
@property (nonatomic) double default_zoom;

/// 缩放时间，单位为 ms，默认为 1000（普通缩放下为 1000）
@property (nonatomic) int zoom_time;

/// 进球前缩放平滑时间（由原始大小扩展到缩放大小的时间），单位为 ms，默认为 500
@property (nonatomic) int zoom_smooth_time_before;

/// 进球后缩放平滑时间（由原始大小扩展到缩放大小的时间），单位为 ms，默认为 500
@property (nonatomic) int zoom_smooth_time_after;

// TODO::
/// 极致追球下的缩放倍数，默认为 5.0
@property (nonatomic) double ball_tracker_zoom;

/// 极致追球下缩放回退倍数，默认为 1.3
@property (nonatomic) double ball_tracker_zoom_after;

/// 缩放类型，默认为 0
/// 0：自动识别判断
/// 1：普通缩放，以篮筐为中心
/// 2：极致追球，以篮球为中心
@property (nonatomic) int zoom_tracker_center_type;

@end


@interface INSMetalBasketballHighlightsFilter : INSMetalFilter

- (instancetype) init;

- (instancetype) initWithConfiguration:(INSMetalBasketballHighlightsFilterConfiguration *) config;

- (void) setDisable: (bool) disable;

- (void) setGoalTime: (double) goal_time;

- (void) setBasketball: (INSiPhoneTrackInfoData*) basketball;

- (void) setBasket: (INSiPhoneTrackInfoData*) basket;

- (void) setZoom : (double) zoom;

- (void) setDefaultZoom : (double) defaultZoom;

- (void) setZoomTime : (int) zoomTime;

- (void) setZoomSmoothTime : (int) zoomSmoothTimeBefore After : (int) zoomSmoothTimeAfter;

- (void) setBallTrackerZoom : (double) ballTrackerZoom;

- (void) setBallTrackerZoomAfter : (double) ballTrackerZoomAfter;

- (void) setZoomTrackerCenterType : (int) zoomTrackerCenterType;

@end

NS_ASSUME_NONNULL_END

