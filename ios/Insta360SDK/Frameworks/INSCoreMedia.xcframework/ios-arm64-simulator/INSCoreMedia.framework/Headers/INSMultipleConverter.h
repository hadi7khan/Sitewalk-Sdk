//
//  INSMultipleConverter.h
//  INSCoreMedia
//
//  Created by pengwx on 2018/1/12.
//  Copyright © 2018年 insta360. All rights reserved.
//


#import <INSCoreMedia/INSProjectionConverter.h>
#import <INSCoreMedia/INSRenderType.h>
#import "INSFovInterpCurveTool.h"


NS_ASSUME_NONNULL_BEGIN

@class INSMultipleInfo;
@class INSLookHerePoint;
//@class INSProjectionParam;
@class INSProjectionInfo;
@class INSScreenRecorder;
@class INSDisplay;
@class INSDisplayConfigManager;
@class INSRecursiveAnimation;

typedef NS_ENUM(NSInteger, INSMultipleConverterVersion) {
    INSMultipleConverterVersionV1 = 0,
    /// app重构版本
    INSMultipleConverterVersionV2 = 1,
};

/// #过度动画曲线类型
typedef NS_ENUM(NSInteger, INSTransitionAnimationFunction)
{
    INSTransitionAnimationFunctionLinear            =0,
    INSTransitionAnimationFunctionSlipInSlipOut     =1,
    INSTransitionAnimationFunctionSlipInFadeOut     =2,
    INSTransitionAnimationFunctionFadeInFadeOut     =3,
    INSTransitionAnimationFunctionFadeInSlipOut     =4,
};

@interface INSMultipleConverter : INSProjectionConverter

-(instancetype)init NS_UNAVAILABLE;
- (instancetype) initWithMultipleInfo:(INSMultipleInfo*)multipleInfo display:(INSDisplay*)display displayConfigManager:(INSDisplayConfigManager*)manager
DEPRECATED_MSG_ATTRIBUTE("Use initWithRecursiveAnimation instead");

- (instancetype) initWithRecursiveAnimation:(INSRecursiveAnimation*)recursiveAnimation
                                    display:(INSDisplay*)display
                       displayConfigManager:(INSDisplayConfigManager*)manager;

/// 新增构造函数
- (instancetype) initWithRecursiveAnimation:(INSRecursiveAnimation*)recursiveAnimation
                                    display:(INSDisplay*)display
                       displayConfigManager:(INSDisplayConfigManager*)manager
                                    version:(INSMultipleConverterVersion)version;

/// 新增构造函数 用户拦截计算部分 animation 生成的点适配到新的 bmg fov 曲线上
- (instancetype) initWithRecursiveAnimation:(INSRecursiveAnimation*)recursiveAnimation
                                    display:(INSDisplay*)display
                       displayConfigManager:(INSDisplayConfigManager*)manager
                                    version:(INSMultipleConverterVersion)version
                            fovInterpCureve:(INSFovInterpCurveTool* _Nullable)fovInterpCureve;



@property (nonatomic) double transitionAnimationDuration;                       //过渡动画时间, 单位s, 默认:2s
@property (nonatomic) BOOL hasScreenRecorderTransitionAnimation;    //screenrecorder 数据是否应用过渡动画，默认:NO

/// 获取内部手势转场状态，不可以修改。只可以通过 beginTransitionAnimation 进行修改.
@property (nonatomic, readonly) BOOL needTransitionAnimation;
//@property (nonatomic) BOOL enableAnimationBeginStateValueCompare;               //是否开启动画的开始状态值比较，开启时，如果开始状态变化不大，不开启动画， 默认：NO

@property (nonatomic, strong, readonly) INSMultipleInfo *multipleInfo DEPRECATED_MSG_ATTRIBUTE("Use INSRecursiveAnimation instead");
@property (nonatomic, strong, readonly) INSRecursiveAnimation *recursiveAnimation;
@property (atomic, strong, readonly) INSDisplay *curDisplay;
@property (atomic, strong, readonly) INSDisplayConfigManager *curConfigManager;
@property (nonatomic, readonly) INSMultipleConverterVersion version;
/**
 获取某个时间点的视图投影信息
 @param timestamp 视频时间点， 单位ms
 @return 投影信息
 */
//- (INSProjectionInfo* __nullable) getProjectionInfoWithTimestamp:(int64_t)timestamp;
- (INSProjectionInfo* __nullable) getProjectionInfoWithTimestamp:(INSMediaPos*)mediaPos;


/**
 * @brief beginTransitionAnimation 开始过渡动画 默认动画曲线效果为缓入缓出
 * @param compareBeginState
 */
- (void) beginTransitionAnimation:(BOOL)compareBeginState;

/**
 * @brief beginTransitionAnimation 开始过渡动画 从当前屏幕取一个点begin,2s后取一个点end .生成一段过度动画 ，这段动画导出不会有效果
 *                                 纯粹是为了解决手势滑动后不微调底数据的时候，能平稳过渡到recorder中的数据
 * @param compareBeginState
 * @param transitionAnimationFunction 过度动画曲线效果
 */
- (void) beginTransitionAnimation:(BOOL)compareBeginState transitionAnimationFunction:(INSTransitionAnimationFunction)transitionAnimationFunction;


/**
 结束过渡动画
 */
- (void) endTransitionAnimation;

/**
 临时应用上前后两个视角的偏差，内部不会持久化这个数据
 方便 app 在不修改编辑数据的情况下，仍能够预览效果
 这种场景无需累积，因为app始终从convert取原始的，也就是每次都是绝对的差，而不是累计的差
 */
- (void) temporaryApplyWithProjectionInfo:(INSProjectionInfo*)curProjectInfo
                          lastProjectInfo:(INSProjectionInfo*)lastProjectInfo;
/**
 取消临时应用视角偏差
 */
- (void) cancelTemporaryApplyProjectionInfoOffset;
@end

NS_ASSUME_NONNULL_END
