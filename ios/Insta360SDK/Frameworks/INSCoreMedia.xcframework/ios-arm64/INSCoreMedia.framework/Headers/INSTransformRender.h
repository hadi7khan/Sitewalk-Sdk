//
//  INSTransformRender.h
//  INSCoreMedia
//
//  Created by pengwx on 2018/8/8.
//  Copyright © 2018年 insta360. All rights reserved.
//

#import "INSRender.h"
#import "INSNormalRender.h"
#import "INSPanoTransPlusAnimationParam.h"

NS_ASSUME_NONNULL_BEGIN

@class INSProjectionConverter;
@class INSTransformRender;
@class INSRealSmartMotionBlurInfo;

@protocol INSTransformRenderDelegate <NSObject>

@optional
- (UIImage *)transformImageForTransformRender:(INSTransformRender *)transformRender transformRatio:(float)ration;

@end

@class INSNvFilter;
@interface INSTransformRender : INSRender

/**
 默认值为INSContentModeScaleToFill
 */
@property (nonatomic) INSContentMode contentMode;

@property (nonatomic, strong, nullable)INSRender* render;
@property (nonatomic, strong, nullable)INSRender* cutRender;
@property (nonatomic, strong) INSProjectionConverter *projectConverter;
@property (nonatomic, strong) INSProjectionConverter *cutProjectConverter;
@property (nonatomic, weak)id<INSTransformRenderDelegate>delegate;

/**
 * 美摄的转场滤镜，只能添加NvsVideoEffectTransition，其他的会出错
 * If you want add effect, such as  NvsVideoEffect、NvsVideoEffectAnimatedSticker、NVEffectCompoundCaption，for transition frames, you should NOT add these effects to the property 'transformNvFilter'.
 * Instead, adding these effect to the 'nvfilter' property of self.render and self.cutRender is the recommended way.
 */
@property (nonatomic, strong, nullable)INSNvFilter *transformNvFilter;

//DEPRECATED!
@property (nonatomic, strong)UIImage *maskImage;

- (INSRender*) createRender:(INSRenderType)type converter:(INSProjectionConverter*_Nullable)converter;

- (INSRender*) createCutRender:(INSRenderType)type  converter:(INSProjectionConverter*_Nullable)converter;

/// useMediaPtsMsInsteadOfClipMediaPtsMs，true表示startTime、endTime、duration为整个projetc时间轴的mediaPtsMs，false表示为当前clip的clipMediaPtsMs，默认为false
/// 在新版本的导出中，startTime是每个clip的clipMediaStartTime，所以直接用MediaTime减去StartTime即可，_useMediaPtsMsInsteadOfClipMediaPtsMs必须为true
/// 旧版导出中，_useMediaPtsMsInsteadOfClipMediaPtsMs
- (void) setStartTimeMs:(double)startTimeMs endTimeMs:(double)endTimeMs;
- (void) setStartTimeMs:(double)startTimeMs endTimeMs:(double)endTimeMs useMediaPtsMsInsteadOfClipMediaPtsMs:(bool)useMediaTimeInsteadOfClipMediaTime;

- (void) setLottieJsonUrl:(NSURL *)jsonUrl;
// 配置新版全景动画转场，https://arashivision.feishu.cn/wiki/wikcncj2vCSFsyBeIu3umQEB5LE
- (void) setPanoTransPlusAnimationParam:(INSPanoTransPlusAnimationParam *)panoTransPlusAnimationParam;
- (void) setRealSmartMotionBlurInfo:(INSRealSmartMotionBlurInfo * _Nullable)motionBlurInfo;

@end

NS_ASSUME_NONNULL_END
