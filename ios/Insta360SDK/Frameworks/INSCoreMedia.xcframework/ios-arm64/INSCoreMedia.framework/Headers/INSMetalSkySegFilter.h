//
//  INSMetalSkySegFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSMetalFilter.h"
#import "INSSkySegRender.h"

NS_ASSUME_NONNULL_BEGIN

@protocol INSRenderModelUpdate;

@interface INSMetalSkySegFilter : INSMetalFilter<INSRenderModelUpdate>

- (instancetype) initWithConfig:(INSSkySegConfiguration *)config;
// 天空不透明度，取值[0, 1]， 取0时完全为前景（用户拍摄素材）天空，取1时完全为后景（服务器分发特效视频）天空
@property (nonatomic) double skyAlpha;
// 环境色，取值[0, 1]， 取0时成片前景部分保持原始色调，取1时前景部分色调调整到与后景色调一致
@property (nonatomic) double colorAdjust;

@end
NS_ASSUME_NONNULL_END
