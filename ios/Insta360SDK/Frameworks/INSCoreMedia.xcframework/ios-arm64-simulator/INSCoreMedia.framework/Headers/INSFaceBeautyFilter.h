//
//  INSFaceTracker.h
//  INSCoreMedia
//
//  Created by HFY on 2019/6/14.
//  Copyright © 2019 insta360. All rights reserved.
//
#import "INSMetalNativeBytedFilter.h"
#import <Foundation/Foundation.h>
#import <CoreVideo/CoreVideo.h>
#import <GLKit/GLKit.h>
//#import "INSFaceBeautyParam.h"
#include <OpenGLES/ES3/gl.h>
#include <OpenGLES/ES3/glext.h>

#import "INSBELicenseHelper.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSFaceBeautyFilter : NSObject

@property (nullable, nonatomic, weak) id<INSMetalNativeBytedFilterDelegate> delegate;

@property (nonatomic, readonly) INSMetalNativeBytedFilterConfiguration* configuration;

- (instancetype)initWithLicenseProvider:(id<INSBELicenseProvider>)licenseProvider DEPRECATED_MSG_ATTRIBUTE("Please use -initWithLicenseProvider:configuration:");

- (instancetype)initWithLicenseProvider:(id<INSBELicenseProvider>)licenseProvider configuration:(INSMetalNativeBytedFilterConfiguration *)configuration;

-(void)needRefresh;

- (nullable NSError *)setup;

- (void)setFilterType:(INSBytedFilterType)type intensity:(float)intensity;

- (float)getIntensityWithType:(INSBytedFilterType)type;

/// 随时设置是否添加美颜，默认为YES，如果设置为NO，可在不销毁美颜对象的情况下，不走美颜的执行流程，可用于提升性能
- (void)setEnable:(BOOL)enable;

- (BOOL)getEnable;

/// 清空并行渲染中的缓存,当切换摄像头、暂停或其他会导致画面不连续的情况下调用。
- (void)cleanPipeline;

- (void)destroy;

- (BOOL)needUpdateScene;
- (void)resetNeedUpdateScene;

@end

NS_ASSUME_NONNULL_END
