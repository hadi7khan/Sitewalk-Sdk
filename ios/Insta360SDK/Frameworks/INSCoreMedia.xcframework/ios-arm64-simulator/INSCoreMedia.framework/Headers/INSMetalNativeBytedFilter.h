//
//  INSMetalNativeBytedFilter.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/11/8.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSMetalNativeFilterBase.h"
#import "INSBELicenseHelper.h"


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSBytedFilterType) {
    // 磨皮
    INSBytedFilterTypeSmooth,
    // 美白
    INSBytedFilterTypeWhite,
    // 锐化
    INSBytedFilterTypeSharp,
    
    // 瘦脸
    INSBytedFilterTypeDeformOverall,
    // 大眼
    INSBytedFilterTypeDeformEye,
    // 鼻翼
    INSBytedFilterTypeDeformNose,
    
};

typedef NS_ENUM(NSUInteger, INSBytedFilterMakeupLevel) {
    INSBytedFilterMakeupLevelPro = 0,
    
    INSBytedFilterMakeupLevelLite,
};

typedef NS_ENUM(NSInteger, INSBytedFilterErrorCode) {
    INSBytedFilterErrorCodeUndefined = 0,
    INSBytedFilterErrorCodeGLContext = -1,
    INSBytedFilterErrorCodeBytedLicense = -2,
    INSBytedFilterErrorCodeBytedOthers = -3,
};

@protocol INSMetalNativeBytedFilterDelegate <NSObject>


/// 当前手机的方向，默认内部会取[[UIDevice currentDevice] orientation];
- (UIDeviceOrientation)deviceOrientation;

/// 当前输入的帧画面，是否是类似系统Camera前置摄像头成像，默认为NO
- (BOOL)frontCameraLikely;

@end

@interface INSMetalNativeBytedFilterConfiguration : NSObject

// 是否开启字节SDK内部的多线程，默认为YES，但是会导致前几帧渲染效果错误，
// 如果对前几帧要求较高(业务上无法丢帧，如图片)，可以设置为NO
@property (nonatomic) BOOL usePipeline;

// 默认为0，小于等于0，则不执行冷启动，否则把第一帧重复送入接口coldStartNum次
@property (nonatomic) int coldStartNum;

// 资源包等级，对美颜三项（磨皮美白锐化）起作用，默认使用pro.
@property (nonatomic) INSBytedFilterMakeupLevel makeupLevel;

// 大分辨率的模式，默认为NO，类似burst拍摄可以打开
@property (nonatomic) BOOL sinlgeMode;

@end

@interface INSMetalNativeBytedFilter : INSMetalNativeFilterBase

@property (nullable, nonatomic, weak) id<INSMetalNativeBytedFilterDelegate> delegate;

@property (nonatomic, readonly) INSMetalNativeBytedFilterConfiguration* configuration;

- (instancetype)initWithLicenseProvider:(id<INSBELicenseProvider>)licenseProvider DEPRECATED_MSG_ATTRIBUTE("Please use -initWithLicenseProvider:configuration:");

- (instancetype)initWithLicenseProvider:(id<INSBELicenseProvider>)licenseProvider configuration:(INSMetalNativeBytedFilterConfiguration *)configuration;

- (nullable NSError *)setup;

- (void)setFilterType:(INSBytedFilterType)type intensity:(float)intensity;

- (float)getIntensityWithType:(INSBytedFilterType)type;

/// 清空并行渲染中的缓存,当切换摄像头、暂停或其他会导致画面不连续的情况下调用。
- (void)cleanPipeline;

- (void)destroy;


@end

NS_ASSUME_NONNULL_END
