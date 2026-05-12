//
//  INSTimeshiftTracker.h
//  INSCoreMedia
//
//  Created by HFY on 2019/11/11.
//  Copyright © 2019 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN
@class INSGyroPBPlayer;
@class INSOrientationPlayer;

typedef NS_ENUM(NSInteger, INSSaliencyDetectMode) {
    INSSaliencyDetectModeFrameInterval = 0,
    INSSaliencyDetectModeKeyFrame = 1
};

@interface INSSaliencyConfiguration : NSObject

//model
@property (nonatomic,nonnull,copy) NSString* trackerModelDir; //追踪模型的目录
@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

@property (nonatomic, copy) NSString *outputJsonPath;

@property (nonatomic) int frameWidth;// 640

@property (nonatomic) int frameHeight;// 320

@property (nonatomic) double durationMs;

@property (nonatomic) double analyzeBeginTimestamp; // in ms, 当视频帧大于时间，才会开始saliency追踪，默认为1000

@property (nonatomic) float maxAngleBetweenDirection; // in degree, 与行进方向的最大角度，超过该角度则放弃track，寻找下一个目标，默认为120

@property (nonatomic) double maxSequenceTimestamp; // in ms, 最长sequenc持续的时间，超过该时长，则放弃track，寻找下一个目标. 默认为15000

@property (nonatomic) float saliencyThresh; // 0.0 ~ , thresh value used to obtain the saliency mask，默认为0.5

@property (nonatomic) int saliencyDetectInterval; // saliency识别的帧间隔，默认为5

@property (nonatomic) int saliencyTrackerInterval; // saliency 追踪的帧间隔，默认为1，即在track模式下，每帧都去track

/// 是否使用速度更快的tracker，默认为NO
@property (nonatomic) BOOL useFastTracker;

/// 某个目标追踪结束后，进入saliency识别时的选帧方法
/// 默认使用FrameInterval的模式，且间隔为saliencyDetectInterval，否则使用下一个关键帧
@property (nonatomic) INSSaliencyDetectMode saliencyDetectMode;

@property (nonatomic) BOOL logOn;

// 输入是否为2:1全景图
@property (nonatomic) BOOL isPano;

@property (nonatomic) int panoWidth;

@property (nonatomic) int panoHeight;

@end

@interface INSSaliencyTracker : NSObject

@property (nonatomic, readonly) INSSaliencyConfiguration *config;

@property (nonatomic, readonly, copy) NSString *offset;

@property (nonatomic, readonly) INSGyroPBPlayer *gyroPlayer;

@property (nonatomic, readonly) INSOrientationPlayer *directionPlayer;

- (nullable instancetype)initWithConfig:(INSSaliencyConfiguration *)config
                                 offset:(NSString *)offset
                             gyroPlayer:(INSGyroPBPlayer *)gyroPlayer
                        directionPlayer:(INSOrientationPlayer *)directionPlayer;

- (BOOL)analyzePixelBuffer:(CVPixelBufferRef)pixelBuffer rightPixelBuffer:(CVPixelBufferRef _Nullable)rightPixelBuffer ptsMs:(double)timestampMs DEPRECATED_MSG_ATTRIBUTE("Please use -analyzePixelBuffer:rightPixelBuffer: ptsMs: isKeyFrame:");

/**
 * 分析一帧结果，这里传入的pixelBuffer是双鱼眼，则为YUV格式， 如果是渲染后的格式，则为BGRA格式, 目前算法仅支持双鱼眼
 * @param pixelBuffer 可能为单鱼眼（go、5.7k左眼）可能为双鱼眼（全景4k）
 * @param rightPixelBuffer 5.7k右眼，可能为空
 * @param timestampMs 视频解码时间戳
 * @param isKeyFrame 当前输入帧是否是关键帧，如果INSSaliencyConfiguration.saliencyDetectMode 为:
 *        INSSaliencyDetectModeKeyFrame 时，isKeyFrame生效
 * @return 是否成功，指的是中途没有出现错误
 */
- (BOOL)analyzePixelBuffer:(CVPixelBufferRef)pixelBuffer rightPixelBuffer:(CVPixelBufferRef _Nullable)rightPixelBuffer ptsMs:(double)timestampMs isKeyFrame:(BOOL)isKeyFrame;

/// 所有的saliency追踪段落，记录在一个文件中
- (int)finish;

@end

NS_ASSUME_NONNULL_END
