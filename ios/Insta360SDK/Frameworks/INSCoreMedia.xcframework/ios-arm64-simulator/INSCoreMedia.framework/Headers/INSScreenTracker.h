//
//  INSScreenTracker.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/6/20.
//  Copyright © 2017年 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <GLKit/GLKit.h>
#import "INSRenderType.h"
#import "INSScreenTrackerRecorderDelegate.h"
#import "INSCoreMedia/INSStitchingInfo.h"

// PB 相关头文件

NS_ASSUME_NONNULL_BEGIN
@class INSScreenTracker;
@class INSDeepTrackerInfo;
@class INSPlayerImage, PBScreenTrackerFovParam;
@protocol INSScreenTrackerDelegate <NSObject>

- (void) tracker:(INSScreenTracker *)tracker failedWithTimestamp:(double)timestamp;

@optional
- (void) tracker:(INSScreenTracker *)tracker didReachBoundaryFov:(float)boundaryFov;

@end


typedef NS_ENUM(NSInteger, INSScreenTrackerSmoothLevel) {
    INSScreenTrackerSmoothLevelHighest = 0, //Covariance(0.5, 40.0, 1.0)
    
    INSScreenTrackerSmoothLevelMiddle = 1, //Covariance(2.0, 40.0, 1.0)
    
    INSScreenTrackerSmoothLevelLowest = 2, //Covariance(5.5, 40.0, 1.0)
    
    INSScreenTrackerSmoothLevelOff = 3, //完全关闭滤波

    INSScreenTrackerSmoothLevelDefault = INSScreenTrackerSmoothLevelHighest,
};

typedef NS_ENUM(NSInteger, INSScreenTrackerTargetFlag) {
    
    INSScreenTrackerTargetFlagUnknown = -1,
    
    INSScreenTrackerTargetFlagPerson = 0,
    
    INSScreenTrackerTargetFlagCar = 1,
    
    INSScreenTrackerTargetFlagDog = 2,
    
    INSScreenTrackerTargetFlagBall = 3,
    
    INSScreenTrackerTargetFlagPersonOrHead = 4,
    
    INSScreenTrackerTargetFlagOthers = 100,
    
    INSScreenTrackerTargetFlagDefault = INSScreenTrackerTargetFlagUnknown,
};
/**
 * 追踪类别：目前分为全景追踪和平面视频追踪。
 *          并非insv视频渲染成的2:1全景平面视频，而是普通mp4视频
 */
typedef NS_ENUM(NSInteger, INSScreenTrackerTypeVideo)
{
    INSScreenTrackerTypeVideoPano       =  0,  // 全景视频
    
    INSScreenTrackerTypeVideoNormalFlat =  1,  // 平面视频
    
    INSScreenTrackerTypeVideoDefault    =  INSScreenTrackerTypeVideoPano,
};

/**
 * 追踪坐标变换： 如果是16x9的视频在9x16的画布上播放，按照不同的小程序要求对坐标进行换算。
 *               光电涂鸦：坐标映射到画布
 *               马路延时：坐标映射到原图
 *
 */
typedef NS_ENUM(NSInteger, INSCoordinateTransform)
{
    INSCoordinateTransformCanvas       =  1,  // 坐标映射到画布
    
    INSCoordinateTransformOriginal     =  2,  // 坐标映射到原片
    
    INSCoordinateTransformDefault      =  INSCoordinateTransformCanvas,
};


@interface INSScreenTrackerFovParam : NSObject<NSSecureCoding>

@property (nonatomic) CGFloat minFov;

@property (nonatomic) CGFloat maxFov;

@property (nonatomic) CGFloat xFov;

// 目标区域与整幅画面的占比，取值 0~1，默认为 0.5
@property (nonatomic) CGFloat idealROIRatio;

// 算法需要的平滑系数，默认为1000
@property (nonatomic) CGFloat smoothCeof;

// 当前render的distance，默认为0，可不设置
@property (nonatomic) CGFloat distance;

// 当前render窗口的宽高比，默认为1，可不设置
@property (nonatomic) CGFloat screenRatio;

- (instancetype)initWithMinFov:(CGFloat)minFov maxFov:(CGFloat)maxFov xFov:(CGFloat)xFov;

- (instancetype)initWithMinFov:(CGFloat)minFov maxFov:(CGFloat)maxFov xFov:(CGFloat)xFov idealROIRatio:(CGFloat)idealROIRatio smoothCoef:(CGFloat)smoothCeof;

#pragma mark - PB Conversion

/// 转换为 PB 对象
- (PBScreenTrackerFovParam *)convertPBObjct;

/// 从 PB 对象创建实例
+ (nullable INSScreenTrackerFovParam *)fovParamWithPBObjct:(PBScreenTrackerFovParam *)pbFovParam;

@end



@interface INSScreenTrackerConfiguration : NSObject

@property (nonatomic) NSMutableString * modelDirPath;                /// FMG 模型的根路径，路径最后无反斜杠 /

@property (nonatomic) NSMutableString * cfgPath;                    /// coreml 模型配置文件的绝对路径

/// 必须配置，指明tracker信息，否则init会失败
@property (nonatomic) INSDeepTrackerInfo *deepTrackerInfo;

/// 必须标记，否则某人按照unknown模式来追
@property (nonatomic) INSScreenTrackerTargetFlag targetFlag;

/// 必须标记，指定是全景视频还是平面视频，否则会init失败
@property (nonatomic) INSScreenTrackerTypeVideo trackerType;

///  是否是单鱼眼视频
@property (nonatomic) BOOL singleFishEyeVideo;

///  是否是广角鱼眼视频
@property (nonatomic) BOOL widePanoVideo;

///  是否自由比例的视频(例如Ace、Ace Pro拍摄)(补丁 在渲染迁移中重构)
@property (nonatomic) BOOL freeProportionVideo;

///  视频旋转 GO2拍摄视频需要旋转180度
@property (nonatomic) GLfloat preRoll;

///  是否支持选旋转
@property (nonatomic) BOOL enableRollingShutter;

///  坐标映射类型 平面追踪需要指定 默认映射到画布上
@property (nonatomic) INSCoordinateTransform transformtype;

///
@property (nonatomic, nullable) INSScreenTrackerFovParam *fovParam;

/// 追踪时，模型旋转过程中的过滤等级，等级越低，平滑效果越差，但会减轻滤波带来的延时效应，默认为highest
@property (nonatomic) INSScreenTrackerSmoothLevel smoothLevel;

/// 追踪帧间隔， 默认为1，表示每帧都进行追踪
@property (nonatomic) NSInteger frameInterval;

/// 是否优化追踪位置，默认为NO，即把识别中心移动到屏幕开始追踪的起始位置；如果开启， 当追踪目标为“person”时，则将取整个追踪域从上至下optimiseHeightRatio为中心，计算旋转时的roi中心点，即模型会下移
@property (nonatomic) BOOL optimisePosition;

/// 默认为0.15
@property (nonatomic) float optimisePositionRatio;

/// 关闭目标固定在中心，默认为NO，即追踪的目标固定在中心，适用于智能追踪； 如果目标不局限在中心，则置为YES
/// 是否固定在中心不是tracker决定的，而是调用者决定的，如果你的应用没有把追踪的目标定在中心，则置为YES
@property (nonatomic) BOOL disableCenterFocus;

/// 是否丢弃掉完成追踪的视频帧，设置为YES时，追踪后的图片无法再实时显示预览效果，默认值为NO
@property (nonatomic) BOOL discardTrackingImage;

/// 是否在追踪过程中动态调整fov，默认为NO
@property (nonatomic) BOOL disableDynamicTrackFov;


// 是否对输入的track区域进行目标提取， 默认NO， 如果在预识别时，没有识别到结果，则置为YES
//@property (nonatomic) BOOL targetExtraction;

/// 是否将屏幕上显示的旋转量和识别框传给recorder，默认为NO
@property (nonatomic) BOOL saveDisplaySmoothedOrientationAndTargetRoi;


@end


@interface INSScreenTracker : NSObject

- (instancetype)init NS_UNAVAILABLE;
/**
 实例声明
 
 @param configuration 配置，需要配置追踪方法，目标类型等
 @param roiRect 初始跟踪区域
 @param trackerWidth 跟踪离屏尺寸
 @param block 跟踪区域回调
 @return 如果返回nil，表示检测器初始化失败，需要检查模型是否放在了指定路径下"INSMedia.bundle/DLResource/coreml" 或者 "INSMedia.bundle/DLResource/mnn"
 */
- (nullable instancetype) initWithConfiguration:(INSScreenTrackerConfiguration *)configuration
                                            ROI:(CGRect)roiRect
                               trackRenderWidth:(int)trackerWidth
                                          block:(void(^)(BOOL isValid, CGRect rect))block;

/// 追踪游走，只能用来处理recorder出来的数据
/// @param data 从INSScreenRecorder-awayFromCenterHandleData获取值
/// @param aspect 追踪视频渲染aspect = width/height
/// @return 处理结果
- (BOOL)handleAwayFromCenterData:(id)data aspect:(float)aspect;

@property (nonatomic, readonly) INSScreenTrackerConfiguration *configuration;

/// 用于预识别到的位置，相对屏幕render view的位置
@property (nonatomic, readonly) CGRect roiRect;
/// 用于追踪的离屏渲染的宽度
@property (nonatomic, readonly) int trackerWidth;

@property (nonatomic, copy, readonly) void(^block)(BOOL, CGRect);

@property (nonatomic, weak, nullable) id<INSScreenTrackerDelegate> delegate;

@property (nonatomic, weak, nullable) id<INSScreenTrackerRecorderDelegate> recorderDelegate;

@property (nonatomic) INSObjectGeometryLevel objectGeometryLevel;


@property (nonatomic) INSStitchType stitchType;


@property (nonatomic, readonly) int trackingImageCount;

@end


NS_ASSUME_NONNULL_END
