//
//  INSSampleGroup.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/1.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSMediaSampleMeta.h"
#import "INSMediaSample.h"
#import "INSMediaSampleList.h"

@class INSPlayerImage;

NS_ASSUME_NONNULL_BEGIN

/// 一个INSSampleGroup最多可以有四个图像数据：5.7K主帧左鱼眼，5.7K主帧右鱼眼，5.7K转场帧左鱼眼，5.7K转场帧右鱼眼；当非5.7K时，则最多有两个图像数据：主帧，转场帧
/// 一个INSMediaSample最多可以有两个图像数据：5.7K左鱼眼，5.7K右鱼眼
@interface INSSampleGroup : NSObject

@property (nonatomic, readonly) INSMediaSampleList *sampleList;

@property (nonatomic, readonly, nullable) INSMediaSampleList *cutsceneSampleList;

@property (nonatomic, readonly) INSMediaSampleMeta *meta;

@property (nonatomic, readonly, nullable) INSMediaSampleMeta *cutsceneMeta;

@property (nonatomic, readonly) BOOL hasCutsceneSamples;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithMediaSamples:(INSMediaSampleList *)sampleList;

- (instancetype)initWithMediaSamples:(INSMediaSampleList *)samplesList cutsceneSamples:(INSMediaSampleList * _Nullable)cutsceneSampleList;

/// 非双路流素材，可以通过以下两个构造方法创建，可以通过sampleList与cutsceneSampleList访问到
- (instancetype)initWithMediaSample:(INSMediaSample *)sample;
- (instancetype)initWithMediaSample:(INSMediaSample *)sample cutsceneSample:(INSMediaSample * _Nullable)cutsceneSample;

/// 主帧的数量，最多为2，则原素材应该是一个5.7K文件，如果主帧为空，则返回0
- (int)sampleFrameCount;

/// @param idx 主帧的宽度，idx应该小于sampleFrameCount， 一般传0，当原素材应该是一个5.7K文件时，可以传1来获取右鱼眼的宽度
/// @return 0 为无效
- (int)frameWidth:(int)idx;

/// 主帧的高度，规则同上
- (int)frameHeight:(int)idx;

- (void)setMeta:(INSMediaSampleMeta *)meta;


/// 转场帧数量
- (int)cutsceneSampelFrameCount;

/// 转场帧宽度
- (int)cutsceneFrameWidth:(int)idx;

/// 转场帧高度
- (int)cutsceneFrameHeight:(int)idx;

- (void)setCutsceneMeta:(INSMediaSampleMeta *)cutsceneMeta;

- (INSPlayerImage*)getPlayerImage;


@end

NS_ASSUME_NONNULL_END
