//
//  INSInstaCameraInput.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2024/11/5.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderModelType.h"
#import "INSStabilizer.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSInstaCameraHistogramUpdateMode) {
    INSInstaCameraHistogramUpdateModeAuto = 0, // 每次有新输入都会获取数据，默认值
    INSInstaCameraHistogramUpdateModeManual = 1, // 只在有发起kINSRenderRequestKeyCameraUpdateHistogram的情况下才获取数据
};

@interface INSInstaCameraHistogramParam : NSObject

@property (nonatomic) INSInstaCameraHistogramUpdateMode mode; //默认为Auto;
@property (nonatomic) INSRenderModelType *renderModelType; //默认为nil，指示如何把解码的原始视频帧渲染成推流的视频帧，与预览的模型无关
@property (nonatomic) INSStabilizer *stabilizer; //默认为nil
@property (nonatomic) int width; //默认值720;
@property (nonatomic) int height; //默认值360;
@property (nonatomic) BOOL requestSampleGroup; //设置为true会在delegate返回samplegroup，通常是为了debug，默认为false

@end

NS_ASSUME_NONNULL_END
