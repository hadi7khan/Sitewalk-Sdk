//
//  INSFMGBasketballOnline.h
//  INSCoreMedia
//
//  Created by Moonstar on 2022/12/8.
//  Copyright © 2022 Moonstar. All rights reserved.
//

/// @篮球自动剪辑 追踪算法接入oc 层封装
/// 1、输入pixelbuffer 以及图片旋转信息 大小等等信息。 输出是否进球/云台转动等等
/// 2、需要初始化蓝框位置 、等待云台返回成功初始化(app)
/// 3、对进球事件和旋转事件需要全部返回给上层
///

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSFMGBasketballConfiguration.h"
#import "INSiPhoneTrackInfoData.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSBasketballHighlightsFilterData : NSObject

- (instancetype)init NS_UNAVAILABLE;
/// 进球时间
@property (nonatomic) double goalTime;
/// 篮球坐标数组
@property (nonatomic) INSiPhoneTrackInfoData *basketball;
/// 篮筐坐标数组
@property (nonatomic) INSiPhoneTrackInfoData *basket;

@end

@interface INSBasketballGetHighlightsFilterDataConfiguration : NSObject

@property (nonatomic) NSURL *url;

@property (nonatomic, copy) void(^progressNotifier)(double progress);

@end

@interface INSFMGBasketballOnline : NSObject

@property (nonatomic) INSFMGBasketballConfiguration *configuration;            // 配置文件

@property (nonatomic) CGRect basketarea;                                       // 篮框位置


- (instancetype)init NS_UNAVAILABLE;


/// 对外暴露的接口 App
- (nullable instancetype) initWithConfiguration:(INSFMGBasketballConfiguration *)configuration;

- (CGRect) resetBasket : (CVPixelBufferRef)pixelBuffer basketarea : (CGRect) basketarea;

- (float) getOrientAngle;

- (INSFMGBasketballResult*) trackerBasketball : (CVPixelBufferRef) pixelBuffer;

- (void) close;

- (INSBasketballHighlightsFilterData*) getHighlightsFilterData:(INSBasketballGetHighlightsFilterDataConfiguration*)config;

- (void) stopGetHighlightsFilterData;

@end

NS_ASSUME_NONNULL_END
