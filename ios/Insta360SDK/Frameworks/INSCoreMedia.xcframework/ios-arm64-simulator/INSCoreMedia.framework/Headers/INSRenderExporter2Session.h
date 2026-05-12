//
//  INSOffscreenRenderSession.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSExporter2Session.h"

NS_ASSUME_NONNULL_BEGIN

@class INSOffscreenRender;
@class INSTransformOffscreenRender;
@class INSMultipleInfo;
@class INSTimeRange;
@class INSUnderwaterInfo;
@class INSBlockDenoiseDataGenerator;
@class INSUnderwaterInfo;
@class INSPanoTransPlusAnimationParam;
@class INSRecursiveAnimation;
@protocol INSFloatageDrawProtocol;
@interface INSExporter2ClipRenderInfo : NSObject

@property (nonatomic) int clipIndex;

@property (nonatomic, strong, nullable) INSOffscreenRender* render;

@property (nonatomic, strong, nullable) INSTransformOffscreenRender* transformRender DEPRECATED_MSG_ATTRIBUTE("Use INSExporter2ClipTransformRenderInfo.transformRender instead");

/// 旧版本用来配置动画的入口，你可以都使用recursiveAnimation
@property (nonatomic, strong, nullable) INSMultipleInfo *multipleInfo DEPRECATED_MSG_ATTRIBUTE("Use INSRecursiveAnimation instead");

/// 用来配置动画，一般是通过MultipleConverter中的属性，内部可以使用这两个类型类生成一个动画类，优先使用recursiveAnimation
@property (nonatomic, strong, nullable) INSRecursiveAnimation *recursiveAnimation;

@property (nonatomic, strong, nullable) INSPanoTransPlusAnimationParam *headPanoTransPlusAnimationParam;

@property (nonatomic, strong, nullable) INSPanoTransPlusAnimationParam *tailPanoTransPlusAnimationParam;

@property (nonatomic, strong, nullable) id<INSFloatageDrawProtocol> floatageDraw;

/// 是否开启MotionBlur，通过INSTimeScale.motionBlurNum配置
//@property (nonatomic) BOOL enableMotionBlur;
//@property (nonatomic, strong, nullable)NSArray<INSTimeRange*> *motionBlurTimeRanges;


/// 是否开启Sequence Denoise 降噪，配置INSExporter2Info.denoiseConfiguration
//@property (nonatomic) BOOL enableDenoise;
//@property (nonatomic) float denoiseLevel;

/// 是否开启block降噪，配置INSExporter2Info.denoiseConfiguration
//@property (nonatomic) BOOL enableBlockDenoise;
//@property (nullable, nonatomic, strong) INSBlockDenoiseDataGenerator *blockDenoiseDataGenerator;


/// 这个算法新版本不支持了，应该业务上也不需要了
//@property (nonatomic) BOOL enableSuperNight;
//@property (nonatomic)float superNightNoiseLevel;

///设置为YES时，慢速插帧时采用复制相同帧的方式来处理, 默认值NO
//@property (nonatomic) BOOL enableTimeScaleCopySameFrame;

/// 是否开启卡通漫画效果，直接配置render
/// @property (nonatomic)BOOL enableCartoon;

/// 是否开启水下色彩还原，直接配置render
//@property (nonatomic, strong, nullable)INSUnderwaterInfo *underwaterInfo;

/// 是否启用全景声, 默认NO
//@property (nonatomic) BOOL enableSpatialAudio;

@end


@interface INSExporter2ClipTransformRenderInfo : NSObject

@property (nonatomic, strong, nullable) INSTransformOffscreenRender* transformRender;

@end

@interface INSExporter2TransformInfo : NSObject

@property (nonatomic) int cutClipIndex;
@property (nonatomic) int nextClipIndex;
@property (nonatomic) double cutStartTime;
@property (nonatomic) double cutEndTime;

@end


@class INSRenderExporter2Session;
@protocol INSRenderExporter2SessionDelegate <NSObject>

// TODO: mark to required
@optional
//@required
/**
 将要渲染clip
 @param exporterSession exporterSession 对象
 @param clipIndex clip 索引序号
 @return 返回clip的配置信息，可以不配置transformRender属性， 如果返回nil，导出流程终止，会直接报错！！！
 */
- (nullable INSExporter2ClipRenderInfo *)exporterSession:(INSRenderExporter2Session *)exporterSession willRenderNewClip:(int)clipIndex;

/**
 将要渲染planePostClip
 @param exporterSession exporterSession 对象
 @param clipIndex clip 索引序号
 @return 返回clip的配置信息
 */

- (INSExporter2ClipRenderInfo *)exporterSession:(INSRenderExporter2Session *)exporterSession willPlaneRenderNewClip:(int)clipIndex;

/**
 将要渲染转场
 @param exporterSession exporterSession 对象
 @param transformInfo 当前转场相关的信息，抛出去用于配置参数
 @return 返回clip的配置信息，必须配置transformRender属性，如果返回nil，导出流程终止，会直接报错！！！
 */
- (nullable INSExporter2ClipTransformRenderInfo *)exporterSession:(INSRenderExporter2Session *)exporterSession willRenderTransform:(INSExporter2TransformInfo *)transformInfo;

@optional
/**
 将要渲染clip
 @param exporterSession exporterSession 对象
 @param clipIndex clip 索引序号
 @param transformInfo transform 参数
 @return 返回clip的配置信息
 */
- (INSExporter2ClipRenderInfo *)exporterSession:(INSRenderExporter2Session *)exporterSession willRenderNewClip:(int)clipIndex transformRenderInfo:(INSExporter2TransformInfo * _Nullable)transformInfo;

@end

@interface INSRenderExporter2Session : INSExporter2Session

@property (nonatomic, readonly, weak) id<INSRenderExporter2SessionDelegate> delegate;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithDataSources:(INSExporter2Source *)dataSource exporterInfo:(INSExporter2Info *)exporterInfo delegate:(nonnull id<INSRenderExporter2SessionDelegate>)delegate;

@end

NS_ASSUME_NONNULL_END



