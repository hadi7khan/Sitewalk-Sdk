//
//  INSSuperRecord.h
//  INSCoreMedia
//
//  Created by 梅加勇 on 2023/6/19.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSWatermark.h"
#import <GLKit/GLKit.h>
#import <UIKit/UIKit.h>
#import "INSEyePoint.h"
#import "INSTrackerSequence.h"
#import "INSFovDistanceReq.h"
#import "INSEyePoint.h"


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSSuperRecordMode) {
    INSSuperRecordModeGetSampleNone,		/// 快拍不返回 sample
    INSSuperRecordModeGetSampleOnce,		/// 快拍返回一帧sample数据 后内部切换到 None
    INSSuperRecordModeGetSampleAlways,		/// 快拍按照设置的 fps返回 sample数据
};
@class INSSampleGroup;

@interface INSSuperRecordModeInfo : NSObject
@property(nonatomic)BOOL enable;                // 是否从渲染session回传视频帧
@property(nonatomic)double width;               // 回传的帧宽
@property(nonatomic)double height;              // 回传的帧高
@property(nonatomic)double srcFps;              // 原片帧率
@property(nonatomic)double dstFps;              // 回传的帧率，与原片帧率不同时，会丢帧或者重复帧
@end

@interface INSFpsSelectInfo : NSObject
@property(nonatomic)BOOL enable;                // 开关丢帧逻辑
@property(nonatomic)double srcFps;              // 原始帧率
@property(nonatomic)double dstFps;              // 目标帧率
@end

@interface INSSuperRecordAspectInfo : NSObject
// 下列frame均由app计算归一化，屏幕左上角为(0, 0)，右下角为(1, 1)
@property(nonatomic)CGRect sphericalPanoFrame;
@property(nonatomic)CGRect flatPanoFrame;
@property(nonatomic)bool hideFlatPano;

@property(nonatomic)float initialAspect;
@property(nonatomic)GLKQuaternion initialOrientation;
@property(nonatomic)float initialPreRoll;
// 默认ratio是-1，表示不会使用这个ratio值
@property(nonatomic)float initialRatio;
// 大窗的信息描述
@property(nonatomic, strong) INSProjectionTypeReq *projectionType;
@property(nonatomic,strong)NSArray<INSEyePoint *>*initialEyePoints;
@property(nonatomic, strong) INSFovInterpCurveTool* fovInterpCurveTool;

@end

@interface INSSuperRecordWaterMark : NSObject
// 下列frame均由app计算归一化，屏幕左上角为(0, 0)，右下角为(1, 1)
@property(nonatomic)INSWatermark* watermark;
@end

@interface INSSuperRecordRes : NSObject
- (instancetype)init NS_UNAVAILABLE;
@property(nonatomic)INSSampleGroup* sampleGroup;
@property(nonatomic)INSSuperRecordMode mode;
@end


@interface INSSuperRecordSnapDataRes : NSObject
- (instancetype)init NS_UNAVAILABLE;
@property(nonatomic)NSData* snapProtobufData;
@end


typedef NS_ENUM(NSInteger, INSSuperRenderSnapTransfromAnimationFunction)
{
    INSSuperRenderSnapTransfromAnimationFunctionLinear            = 0,    /// 线性平滑
    INSSuperRenderSnapTransfromAnimationFunctionSlipInSlipOut     = 1,    /// 快入快出
    INSSuperRenderSnapTransfromAnimationFunctionSlipInFadeOut     = 2,    /// 快入缓出
    INSSuperRenderSnapTransfromAnimationFunctionFadeInFadeOut     = 3,    /// 缓入缓出 (default)
    INSSuperRenderSnapTransfromAnimationFunctionFadeInSlipOut     = 4,    /// 缓入快出
};


typedef NS_ENUM(NSInteger,INSSupreRenderSnapVideoAspectRatio)
{
    INSSupreRenderSnapVideoAspectRatio1_1                         = 0,
    INSSupreRenderSnapVideoAspectRatio9_16                        = 1,
    INSSupreRenderSnapVideoAspectRatio16_9                        = 2,
    INSSupreRenderSnapVideoAspectRatio235_100                     = 3,
};


@interface INSSuperRecordSnapConfig : NSObject
@property(nonatomic)INSTrackerSequence* forwardDirectionAnimation;   			                        // app提前解析好的前进方向信息
@property(nonatomic)INSTrackerSequence* heroFollowAnimation;         			                        // app提前解析好的主角视角信息
@property(nonatomic)double surround_360_time_ms;                     			                        // 360环绕时间
@property(nonatomic)double surround_360_smooth_time_ms;              	                                // 360环绕pitch回正时间
@property(nonatomic)INSSuperRenderSnapTransfromAnimationFunction tr_function;	                        // 过度动画的平滑方式   -  前进/主角
@property(nonatomic)INSSuperRenderSnapTransfromAnimationFunction se_function;                           // 环绕动画/左右180/360动画 类型
@property(nonatomic)double tr_time_ms;                                                                  // 过度动画的时间      -  前进/主角
@property(nonatomic)bool openDebug;											                            // 是否打开 debug 开关
@property(nonatomic)double surround_180_time_ms;                                                        // 180左右环绕的时间
@property(nonatomic)INSSupreRenderSnapVideoAspectRatio aspect_ratio;                                    // 当前的画面比例
@property(nonatomic)NSMutableDictionary<NSNumber*, NSMutableArray<INSEyePoint *> *> *eyePointConfig;    // 存放各个比例下的 EyePoint值
@property(nonatomic)double asteroid_rotate_degree;                                                      // 小行星转动角度
@property(nonatomic)double asteroid_rotate_time_ms;                                                     // 小行星旋转时间
@property(nonatomic)double asteroid_transition_time_ms;                                                 // 小行星过渡时间
@property(nonatomic)bool is_panoramic_picture;                                                          // 是否全景图片
@property(nonatomic)double trim_start_time_ms;                                                          // trim 开始时间
@property(nonatomic)double trim_end_time_ms;                                                            // trim 结束时间

@end




typedef NS_ENUM(NSInteger, INSSuperRecordSnapInteractionMode) {
    INSSuperRecordSnapInteractionModeHeadTrackerPlusGesture = 0,    // 旧快拍的重力感应+手势模式
    INSSuperRecordSnapInteractionModeForwardDirection       = 1,    // 前进方向
    INSSuperRecordSnapInteractionModeHeroFollow             = 2,    // 主角视角
    INSSuperRecordSnapInteractionModePanoramicView          = 3,    // 环视360
    INSSuperRecordSnapInteractionModeJoystick               = 4,    // 摇杆取景
    INSSuperRecordSnapInteractionModeDeeptracker            = 5,	// 快拍界面深度追踪
    INSSuperRecordSnapInteractionModeSurround180Right       = 6,    // 向右转 180 度
    INSSuperRecordSnapInteractionModeSurround180Left        = 7,    // 向左转 180 度
    INSSuperRecordSnapInteractionModeAsteroidRotate         = 8,    // 小行星旋转
};




typedef NS_ENUM(NSInteger, INSSuperRecordSnapPreviewerState) {
    INSSuperRecordSnapPreviewerStatePause = 0,
    INSSuperRecordSnapPreviewerStatePlay = 1,
};


typedef NS_ENUM(NSInteger,INSSuperRecordSnapRecordingState)
{
    INSSuperRecordSnapRecordingStateRecording = 0,
    INSSuperRecordSnapRecordingStatePreviewer = 1,
};

@interface INSSuperRecordSnapJoystickStatus : NSObject
@property(nonatomic) CGPoint direction; // 模长 * 单位方向向量
@end

@interface INSSuperRecordSnapInteractionModeChange : NSObject
@property(nonatomic) INSSuperRecordSnapInteractionMode oldMode;
@property(nonatomic) INSSuperRecordSnapInteractionMode newMode;
@end


NS_ASSUME_NONNULL_END
