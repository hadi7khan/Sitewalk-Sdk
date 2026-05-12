//
//  InsFrameEncoder.h
//  INSCoreMedia
//
//  Created by 胡康 on 2024/3/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef InsFrameEncoder_h
#define InsFrameEncoder_h

#import <Foundation/Foundation.h>
#import "INSDemuxerInfo.h"
#import "INSPacketDecoder.h"

/// 支持的旋转角度
typedef NS_ENUM(NSInteger, INSFrameEncodeRotate)
{
    INSRotateCounterClockwise90,
    INSRotateCounterClockwise90Mirrored,
    INSRotateNone,
    INSRotateNoneMirrored,
    INSRotateClockwise90,
    INSRotateClockwise90Mirrored,
    INSRotateClockwise180,
    INSRotateClockwise180Mirrored,
};

@interface INSFrameEncodeSettings : NSObject

//default h264
- (void) setCodecId:(int32_t)codecId;

- (void) setWidth:(NSInteger)width;

- (void) setHeight:(NSInteger)height;

- (void) setBitrate:(int)bitrate;

- (void) setFps:(double)fps;

//default -1 or (fps + 0.5) if codecId is h264
- (void) setVideoGopSize:(int32_t)videoGopSize;

- (void) setColorRange:(INSVideoAssetColorRange)colorRange;

- (void) setColorSpace:(INSVideoAssetColorSpace)colorSpace;

- (void) setGop:(int)gop;

- (void) setRotate:(INSFrameEncodeRotate)rotate;

- (void) setMirror:(bool)enable;

- (void) setAspect:(double)aspect;

@end
@interface INSFrameEncoder : NSObject

- (NSError* _Nullable) setup:(INSFrameEncodeSettings* _Nonnull)settings;

//outDatas是将若干个AVPacket序列化之后的二进制数据
//内存结构为：
//AVPacket + AVPacket.dat + AVPacket + AVPacket.dat + ...
- (NSError* _Nullable) encode:(CVPixelBufferRef _Nullable)pixelBuffer outDatas:(NSMutableArray<INSEncodedData*>*_Nonnull*_Nonnull)outDatas;

//编码器的extradata，需要将这个数据作为解码器的配置参数
- (NSData* _Nonnull) getExtradata;

@end

#endif /* InsFrameEncoder_h */
