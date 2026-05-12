//
//  INSPanoTransPlusAnimation.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/7/28.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSPanoTransPlusAnimationParam.h"

NS_ASSUME_NONNULL_BEGIN

@class INSProjectionInfo;

/// @brief 从json中读取的参数，便于给转场filter提供信息
@interface INSAlphaTransitionParam : NSObject
/// @brief json中的值，范围是 0~1，用于设置`转场时间`的分割点
/// `转场时间` 表示 转场结束媒体时间 - 转场开始媒体时间
/// eg:  0.5 表示转场的中心点在于 `转场时间`*0.5，
/// eg:  0.7 表示转场的中心点在于 `转场时间`*0.7，
/// eg:  则alpha滤镜执行的时间公式为，其中duration为turningPoint下面的变量
/// ```cpp
/// std::min(duration/2, std::min(`转场时间`*t, `转场时间`*(1-t))
/// ```
@property (nonatomic) double turningPoint;
/// @brief json中的值，用来设置alpha Transition 的执行时间
@property (nonatomic) double duration;
/// @brief json中的值，用于设置 transition 插值的函数
@property (nonatomic, copy) NSString * transitionFile;
@end

@interface INSPanoTransPlusAnimation : NSObject

/// @brief 从全景转场json中解析，获取到的 "alphaTransition" 信息
@property (nonatomic, readonly, strong) INSAlphaTransitionParam* alphaTransitionParam;


- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithParam:(INSPanoTransPlusAnimationParam *)param;

/**
 * @brief initWithParam 如果进入新的播放页面 需要配置当前的 fov 曲线进行适配
 * @param param 全景转场参数
 * @param fovInterpCurveTool 新的 bmg 曲线计算工具
 */
- (instancetype)initWithParam:(INSPanoTransPlusAnimationParam *)param fovInterpCurveTool:(INSFovInterpCurveTool*)fovInterpCurveTool;



/// @brief 全景全场使用
- (INSProjectionInfo *)getProjectionInfoAtMediaTimeMs:(double)mediaTimeMs;

/// @brief 获取转场滤镜应用的开始时间
- (double)alphaStartMediaTimeMs;

/// @brief 获取转场滤镜应用的时长
- (double)alphaDurationMs;

@end

NS_ASSUME_NONNULL_END
