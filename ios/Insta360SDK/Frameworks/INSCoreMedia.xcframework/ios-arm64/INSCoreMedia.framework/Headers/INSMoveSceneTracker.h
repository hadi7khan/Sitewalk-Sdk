//
//  INSMoveSceneTracker.h
//  INSCoreMedia
//
//  Created by dml on 2023/5/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#include <CoreVideo/CVPixelBuffer.h>
#include <CoreVideo/CVPixelBufferPool.h>
#import "INSRenderType.h"
#import "INSSceneModelMap.h"
@class INSGyroPBPlayer;
@class INSRender;
@class INSProjectionInfo;
@class INSScreenTrackerFovParam;
@class INSScreenRecorder;

#pragma mark - INSMoveSceneConfig

NS_ASSUME_NONNULL_BEGIN

@interface INSMoveSceneConfiguration : NSObject
//model
@property (nonatomic,nonnull,copy) NSString* trackerModelDir; //追踪模型目录
@property (nonatomic) BOOL isDebug;
@property (nonatomic, copy, nullable) NSString *debugPath;
@property (nonatomic, strong, nullable) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

/// 传入当前render，会生成属性列表中的数据
- (nullable instancetype) initWithRender:(INSRender *)render fovParam:(INSScreenTrackerFovParam *)fovParam roi:(CGRect)roi trackerWidth:(int)trackerWidth;
@end



#pragma mark - INSMoveSceneTracker

@interface INSMoveSceneTracker : NSObject

@property (nonatomic, readonly) INSMoveSceneConfiguration *config;

- (nullable instancetype)initWithConfig:(INSMoveSceneConfiguration *_Nullable)config;

/** 追踪一帧，传入双鱼眼帧
 * @param pixelBuffer 左帧
 * @param rightPixelBuffer 右帧，5.7k文件才有
 * @param timestampMs 当前帧的时间戳
 * @return NO说明追踪失败，需要把分析停掉，可以通过recover重新开始追踪
 */

- (BOOL)analyzePixelBuffer:(CVPixelBufferRef)pixelBuffer rightPixelBuffer:(CVPixelBufferRef _Nullable)rightPixelBuffer ptsMs:(double)timestampMs;

- (INSScreenRecorder*_Nullable)getRecorder;

- (BOOL)recoverTrackerWithNewConfig:(INSMoveSceneConfiguration *_Nonnull)config;

- (BOOL)continueTrackerWithConfig:(INSMoveSceneConfiguration *_Nonnull)config;
@end

NS_ASSUME_NONNULL_END
