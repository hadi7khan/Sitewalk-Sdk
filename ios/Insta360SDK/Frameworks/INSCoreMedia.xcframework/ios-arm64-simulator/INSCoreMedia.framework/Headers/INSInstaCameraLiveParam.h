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

typedef NS_ENUM(NSUInteger, INSInstaCameraLiveParamChannel) {
    INSInstaCameraLiveParamChannelMono = 1,
    INSInstaCameraLiveParamChannelStereo = 2
};

@interface INSInstaCameraLiveParam : NSObject
/**
 * video param
 */
@property (nonatomic) INSRenderModelType *renderModelType; //默认为nil，指示如何把解码的原始视频帧渲染成推流的视频帧，与预览的模型无关
@property (nonatomic) INSStabilizer *stabilizer; //默认为nil
@property (nonatomic) int width;
@property (nonatomic) int height;
@property (nonatomic) double fps;
@property (nonatomic) int bitrate;
@property (nonatomic, copy) NSString *format;
@property (nonatomic, copy) NSString *path;
@property (nonatomic) BOOL isSpherical; //whether output video is spherical video
@property (nonatomic) int pendingVideoCount; //default:60, maximum cache live pending video count(sometimes live fps too slow(eg: 1)),if exceed ,discard
@property (nonatomic) BOOL enableX264Encoder;
@property (nonatomic, nullable) NSString *x264Preset; //set x264Preset: "veryfast" when enableX264Encoder is true
@property (nonatomic) BOOL requestSampleGroup; //设置为true会在delegate返回samplegroup，通常是为了debug，默认为false

/**
 * audio param
 */
@property (nonatomic) int pendingAudioCount; //default:120, maximum cache live pending audio count(sometimes live fps too slow(eg: 1)),if exceed ,discard
@property (nonatomic) int channels;
@property (nonatomic) int sampleRate;
@property (nonatomic) int audioBitrate;

/**
 * set timeout (in microseconds) of socket I/O operations
 * default is 15s
 */
@property (nonatomic) int rtmpTcpTimeoutUs;

@end

NS_ASSUME_NONNULL_END
