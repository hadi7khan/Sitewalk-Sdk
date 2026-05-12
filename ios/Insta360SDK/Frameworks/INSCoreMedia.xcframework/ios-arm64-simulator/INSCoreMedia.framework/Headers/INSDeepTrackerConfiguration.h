//
//  INSDeepTrackerConfiguration.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/18.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
/// TODO: delete
#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSDisplay.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSDeepTrackerSmoothLevel) {
    INSDeepTrackerSmoothLevelOff = -1,          // 完全关闭滤波
    
    INSDeepTrackerSmoothLevelAuto = 0,          // 自动根据目标大小计算
    
    INSDeepTrackerSmoothLevelLowest = 1,        //Covariance(5.5, 40.0, 1.0)
    
    INSDeepTrackerSmoothLevelMiddle = 2,        //Covariance(2.0, 40.0, 1.0)
    
    INSDeepTrackerSmoothLevelHighest = 3,       //Covariance(0.5, 40.0, 1.0)
    
    INSDeepTrackerSmoothLevelSuperHighest = 4,  //Covariance(0.01, 40.0, 1.0)
    
    INSDeepTrackerSmoothLevelDefault = INSDeepTrackerSmoothLevelHighest,
};

typedef NS_ENUM(NSInteger, INSDeepTrackerTargetFlag) {
    
    INSDeepTrackerTargetFlagUnknown = -1,
    
    INSDeepTrackerTargetFlagPerson = 0,
    
    INSDeepTrackerTargetFlagCar = 1,
    
    INSDeepTrackerTargetFlagDog = 2,
    
    INSDeepTrackerTargetFlagBall = 3,
    
    INSDeepTrackerTargetFlagPersonOrHead = 4,
    
    INSDeepTrackerTargetFlagOthers = 100,
    
    INSDeepTrackerTargetFlagDefault = INSDeepTrackerTargetFlagUnknown,
};

typedef NS_ENUM(NSInteger, INSDeepTrackerType)
{
	INSDeepTrackerTypeUnknown  =  -1,
	
	INSDeepTrackerTypePano	   =   0,
	
	INSDeepTrackerTypeFlat     =   1,
	
	INSDeepTrackerTypeDefault  =   INSDeepTrackerTypeUnknown,
};

@interface INSDeepTrackerFovParam : NSObject<NSSecureCoding>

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

@end

@class INSDeepTrackerInfo;
@interface INSDeepTrackerConfiguration : NSObject

- (instancetype)initWithTrackerModelDir:(nonnull NSString*) trackerModelDir;

@property (nonatomic) INSDeepTrackerType deepTrackType;

/// 必须配置，指明tracker信息，否则init会失败
@property (nonatomic) INSDeepTrackerInfo *deepTrackerInfo;

/// 必须标记，否则某人按照unknown模式来追
@property (nonatomic) INSDeepTrackerTargetFlag targetFlag;

///
@property (nonatomic, nullable) INSDeepTrackerFovParam *fovParam;

/// 追踪时，模型旋转过程中的过滤等级，等级越低，平滑效果越差，但会减轻滤波带来的延时效应，默认为highest
@property (nonatomic) INSDeepTrackerSmoothLevel smoothLevel;

/// 追踪帧间隔， 默认为1，表示每帧都进行追踪
@property (nonatomic) NSInteger frameInterval;

/// 是否优化追踪位置，默认为NO，即把识别中心移动到屏幕开始追踪的起始位置；如果开启， 当追踪目标为“person”时，则将取整个追踪域从上至下optimiseHeightRatio为中心，计算旋转时的roi中心点，即模型会下移
@property (nonatomic) BOOL optimisePosition;

/// 默认为0.15
@property (nonatomic) float optimisePositionRatio;

/// 关闭目标固定在中心，默认为NO，即追踪的目标固定在中心，适用于智能追踪； 如果目标不局限在中心，则置为YES
/// 是否固定在中心不是tracker决定的，而是调用者决定的，如果你的应用没有把追踪的目标定在中心，则置为YES
/// 这个特性一直没有用过，所以在bmg中，我们也不支持这个特性
@property (nonatomic) BOOL disableCenterFocus;

/// 是否丢弃掉完成追踪的视频帧，设置为YES时，追踪后的图片无法再实时显示预览效果，默认值为NO
@property (nonatomic) BOOL discardTrackingImage;

/// 是否在追踪过程中动态调整fov，默认为NO
@property (nonatomic) BOOL disableDynamicTrackFov;

@property (nonatomic) BOOL useDynamicStitching;

/// 透传属性 只用于序列化结果数据用
@property (atomic, strong) INSDisplay *display_tracking_before;

/// 下面的用于bmg渲染 其中离屏渲染的参数是必须填写的
///  离屏渲染的宽度
@property (nonatomic, assign) int trackerWidth;
///  离屏追踪比例，trackerWidth/trackerHeight
@property (nonatomic, assign) float trackerAspect;

/// 当前屏幕(画布)的宽
@property (nonatomic, assign) int displayWidth;
/// 当前屏幕(画布)的比例
@property (nonatomic,assign) float displayAspect;

/// 原始追踪框
@property (nonatomic, assign) CGRect trackerRect;

/// 追踪模型configFile路径
@property (nonatomic, copy) NSString *configFilePath;
/// 模型存储路径
@property (nonatomic, copy, nonnull) NSString *modelPathPrefix;
///  debug开关
@property (nonatomic, assign) bool enableDebug;


@property (nonatomic, assign) double beginTimeMs;

@property (nonatomic, assign) double endTimeMs;

 
/// @brief preloadDeepTrackerPerson 追人使用的是coreMl 追踪器 但是首次使用耗时高达1300ms(iphone13)
///        新增一个类方法，初始化调用一次coreml ,这样后面再使用的时候耗时会大幅度降低
/// @param modelPath 模型路径
+ (void) preloadDeepTrackerPerson:(NSString*)modelPath;

@end

NS_ASSUME_NONNULL_END
