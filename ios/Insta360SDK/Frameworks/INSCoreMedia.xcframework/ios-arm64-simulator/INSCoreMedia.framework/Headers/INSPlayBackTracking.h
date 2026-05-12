//
//  PlayBackTrackingData.h
//  INSCoreMedia
//
//  Created by 封睿文 on 2025/7/1.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSPlayerImage.h"
NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, PlayBackEvent) {
    PlayBackEvent_Change_Clip,
    PlayBackEvent_Enter_CutScene,
    PlayBackEvent_Exit_CutScene,
    PlayBackEvent_Seek,
    PlayBackEvent_Pause,
    PlayBackEvent_Shutdown,
};

typedef NS_ENUM(NSUInteger, RenderEvent) {
    RenderEvent_Begin,
    RenderEvent_End,
    RenderEvent_Pause,
};

typedef NS_ENUM(NSUInteger, RenderTrackRenderUseCase) {
    RenderTrackRenderUseCase_Play,
    RenderTrackRenderUseCase_Recoder,
    RenderTrackRenderUseCase_Track,
};

typedef NS_ENUM(NSUInteger, RenderTrackDeliveryMode) {
    RenderTrackDeliveryMode_FIFO,
    RenderTrackDeliveryMode_MAILBOX,
};

@interface INSRenderTrackInfo : NSObject
@property (nonatomic, assign) RenderTrackRenderUseCase useCase;
@property (nonatomic, assign) RenderTrackDeliveryMode deliveryMode;
@property (nonatomic, copy) NSString * funcs;
@end

@interface INSPlayBackTrackingUnitData : NSObject
@property (nonatomic, assign) double clipIndex;
@property (nonatomic, assign) double fps;
@property (nonatomic, assign) double srcPtsMs;
@property (nonatomic, assign) double mediaPtsMs;
- (instancetype)initWithFPS:(double)fps srcPtsMs:(double)srcPtsMs mediaPtsMs:(double)mediaPtsMs clipIndex:(double)clipIndex;
@end

@interface INSPlayBackTrackingPacketData : NSObject
@property (nonatomic, assign) double warningDelayMs;
@property (nonatomic, assign) double cut_scene_duration_ms;
@property (nonatomic, assign) double avg_fps;
@property (nonatomic, assign) double beginMediaPtsMs;
@property (nonatomic, assign) double endMediaPtsMs;
@property (nonatomic, assign) int clipIndex;
@property (nonatomic, assign) long long beginTimeMs;
@property (nonatomic, assign) long long endTimeMs;
- (instancetype)initWithAvgFPS:(double)avgFps beginMediaPtsMs:(double)beginMediaPtsMs endMediaPtsMs:(double)endMediaPtsMs warningDelayMs:(double)warningDelayMs beginTimeMs:(long long)beginTimeMs endTimeMs:(long long)endTimeMs clipIndex:(int)clipIndex;
@end

@interface INSPlayBackTrackingData : NSObject
@property (nonatomic, strong) NSMutableArray<INSPlayBackTrackingPacketData *> * playBackTrackingPacketDatas;
@end

@interface INSPlayBackTimeInfo : NSObject
@property (nonatomic, assign) BOOL   iscutScene;
@property (nonatomic, assign) double srcPtsMs;
@property (nonatomic, assign) double mediaPtsMs;
@property (nonatomic, assign) int clipIndex;
- (instancetype)initWith:(BOOL)iscutScene srcPtsMs:(double)srcPtsMs mediaPtsMs:(double)mediaPtsMs clipIndex:(int)clipIndex;
@end

@interface INSPlayBackTracking : NSObject
@property (nonatomic, strong) INSPlayBackTrackingData * playBackTrackingData;
- (void)resetData;
- (void)playBackTracking:(INSPlayBackTimeInfo*)timeInfo;
- (void)trackEndByEvent:(PlayBackEvent)event;
@end


@interface INSRenderTrackingPacketData : NSObject
@property (nonatomic, assign) double warningDelayMs;
@property (nonatomic, assign) double avg_fps;
@property (nonatomic, assign) double avg_render_performance_fps;
@property (nonatomic, assign) long long beginTimeMs;
@property (nonatomic, assign) long long endTimeMs;
@property (nonatomic, copy) NSString* useCase;
@property (nonatomic, copy) NSString* deliveryMode;
@property (nonatomic, copy)   NSString * funcs;
- (instancetype)initWithAvgFPS:(double)avgFps renderPerformanceFps:(double)renderPerformanceFps warningDelayMs:(double)warningDelayMs beginTimeMs:(long long)beginTimeMs endTimeMs:(long long)endTimeMs;
@end

@interface INSRenderTrackingData : NSObject
@property (nonatomic, strong) NSMutableArray<INSRenderTrackingPacketData *> * renderTrackingPacketDatas;
@end

@interface INSRenderTracking : NSObject
@property (nonatomic, strong, nullable) INSRenderTrackInfo * currentTrackInfo;
@property (nonatomic, strong) INSRenderTrackingData * renderTrackingData;
- (void)resetData;
- (void)renderTracking:(RenderEvent)event trackInfo:(INSRenderTrackInfo*)info;
@end


//@property (nonatomic, assign) NSInteger renderFrameRate;
//@property (nonatomic, assign) double    renderCostAvgMs;
//@property (nonatomic, copy)   NSString *renderFunctions;
//@property (nonatomic, copy)   NSString *frameDeliveryMode;
NS_ASSUME_NONNULL_END
