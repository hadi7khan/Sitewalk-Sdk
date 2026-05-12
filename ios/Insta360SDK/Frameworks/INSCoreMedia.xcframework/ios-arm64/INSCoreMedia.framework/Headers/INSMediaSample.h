//
//  INSMediaSample.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/10/25.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>


NS_ASSUME_NONNULL_BEGIN

@class INSPlayerImage;
@class INSMediaSampleMeta;
@interface INSMediaSample : NSObject

- (instancetype)init NS_UNAVAILABLE;

+ (INSMediaSample *)mediaSampleWithPixelBuffer:(CVPixelBufferRef)pixelBuffer;

+ (INSMediaSample *)mediaSampleWithPixelBuffer:(CVPixelBufferRef)pixelBuffer timestampMs:(double)timestampMs;

+ (INSMediaSample *)mediaSampleWithPixelBuffer:(CVPixelBufferRef)pixelBuffer timestampMs:(double)timestampMs rotation:(double)rotation;

+ (INSMediaSample *)mediaSampleWithData:(NSData *)data;

/// @discussion 相当于[mediaSampleWithImage: applyImageOrientation:]，且applyImageOrientation为YES
+ (INSMediaSample *)mediaSampleWithImage:(UIImage *)image;

/// @param applyImageOrientation 是否使用UIImage中的imageOrientation属性来给送去渲染的帧赋值，如果设置为True，渲染结果会自带矫正效果；否则渲染结果不带矫正效果，可能需要调用者自行矫正
+ (INSMediaSample *)mediaSampleWithImage:(UIImage *)image applyImageOrientation:(BOOL)applyImageOrientation;

+ (INSMediaSample *)mediaSampleWithURL:(NSURL *)url;

/// 这是一个耗时方法，包括你用mediaSampleWithImage生成一个实例对象，这也是一个耗时方法
/// 明确INSMediaSample的使用方向，当你有getImage的需求时，你一定不是通过mediaSampleWithImage构建的这对象，此时，INSMediaSample是Render返回给你的结果，getImage方法把C++的图像数据，转为UIImage。
- (nullable UIImage *)getImage;

- (nullable NSData *)getData;

- (nullable CVPixelBufferRef)pixelBuffer;

- (INSMediaSampleMeta *)meta;

/// 如果调用者用上述单例方法创建一个INSMediaSample对象，情况一定是：不使用sdk提供的解码组件（播放器或者抽帧器）。
/// 此时，构造方法中会给一组默认值，然后通过setMeta的形式更新。
/// 至于meta的来源，一定是业务上通过正规SDK组件得到的，否则无法保证其正确性
- (void)setMeta:(INSMediaSampleMeta *)meta;

@end

NS_ASSUME_NONNULL_END
