//
//  INSExternalCameraSession.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2024/11/5.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSInstaCameraSessionConfig.h"
#import "INSInstaCameraInput.h"
#import "INSInstaCameraOutput.h"
#import "INSRenderSession.h"
#import "INSRealtimeStabilizer.h"
#import "INSSampleGroup.h"

NS_ASSUME_NONNULL_BEGIN

@class INSInstaCameraSession;

@protocol INSInstalCameraSessionDelegate <INSRenderSessionDelegate>

@optional
/// 整个sessino期间所有错误都会在这个回调，error会来自任意线程
/// 如果直播相关的错误发生（通常是网络问题，参数错误），error code为-14002，内部会销毁掉直播模块，app按需同步
/// 解码失败error code为INSTACAMERA_DECODE_ERROR，-14004
- (void)session:(INSInstaCameraSession *)session didOccurWithError:(NSError *)error;

/// 每次跳过非关键帧都会抛出
- (void)sessionDidSkipNotKeyFrame:(INSInstaCameraSession *)session;

/// 每次超过缓存帧大小都会抛出
- (void)sessionDidDropPacketCache:(INSInstaCameraSession *)session;

/// 监听视频流，每次切流都应该触发，否则情况不对
/// streamId与视频帧meta的clipIndex对应
/// isDual为true代表两路视频流
- (void)session:(INSInstaCameraSession *)session streamChangeWithId:(int)streamId isDual:(BOOL)isDual;

/// 只有这个回调触发了才算直播开启成功，因为需要等待网络成功返回
- (void)sessionStartLiveDidSuccess:(INSInstaCameraSession *)session;

- (void)session:(INSInstaCameraSession *)session dropPacketWithPtsMs:(int64_t)ptsMs isKeyFrame:(BOOL)isKeyFrame;

- (BOOL)session:(INSInstaCameraSession *)session shouldRenderSample:(nullable INSSampleGroup *)sampleGroup;

- (void)session:(INSInstaCameraSession *)session putSampleToSourceWithPtsMs:(int64_t)ptsMs isKeyFrame:(BOOL)isKeyFrame;

- (void)session:(INSInstaCameraSession *)session onHistogramBrightnessData:(nullable NSArray<NSNumber *> *)data sampleGroup:(nullable INSSampleGroup *)sampleGroup;

@end

@interface INSInstaCameraSession : NSObject <INSRenderSession>

@property (nonatomic, readonly) INSInstaCameraSessionConfig *config;

@property (nonatomic, readonly) INSInstaCameraInput *mediaInput;

@property (nonatomic, readonly) INSInstaCameraOutput *renderOutput;

@property (nonatomic, readonly, weak) id<INSInstalCameraSessionDelegate> delegate;

@property (nonatomic, readonly) INSRealtimeStabilizer *stabilizer;

- (instancetype)initWithConfig:(INSInstaCameraSessionConfig *)config input:(INSInstaCameraInput *)mediaInput output:(INSInstaCameraOutput *)renderOutput stabilizer:(INSRealtimeStabilizer *)stabilizer delegate:(id<INSInstalCameraSessionDelegate>)delegate;

/// 只能在running为NO时更新
- (BOOL)updateConfig:(INSInstaCameraSessionConfig *)config;

- (BOOL)isPaused;

- (void)clearScreen;

- (void)pauseWithClearSource:(BOOL)clearSource clearCurrTex:(BOOL)clearCurrTex;

#pragma mark - INSRenderSession
//same as [session pauseWithClearSource:YES clearCurrTex:YES]
- (void)pause;

- (void)clearSourceAndPause:(BOOL)needPause;

- (void)resume;

@end

NS_ASSUME_NONNULL_END
