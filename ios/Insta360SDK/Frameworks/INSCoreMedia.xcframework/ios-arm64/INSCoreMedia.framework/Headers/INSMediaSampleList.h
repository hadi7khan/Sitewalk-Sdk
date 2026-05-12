//
//  INSMediaSampleList.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/9/26.
//  Copyright © 2023 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>

/// @discussion 由于存在5.7K文件，一帧是由两个图像组成的，所以必须在INSMediaSample与INSSampleGroup添加这个数据结构保证更好的封装性

NS_ASSUME_NONNULL_BEGIN

@class INSMediaSample;
@interface INSMediaSampleList : NSObject

/// 帧数据
@property (nonatomic, readonly) INSMediaSample *sample;

/// 5.7K 另一路，可为空
@property (nonatomic, readonly, nullable) INSMediaSample *secondarySample;

- (instancetype)initWithSample:(INSMediaSample *)sample;
- (instancetype)initWithSample:(INSMediaSample *)sample secondarySample:(INSMediaSample * _Nullable)secondarySample;

@end

NS_ASSUME_NONNULL_END
