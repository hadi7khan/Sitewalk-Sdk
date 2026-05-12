//
//  INSFMGTrackerConfiguration.h
//  INSCoreMedia
//
//  Created by Moonstar on 2022/8/30.
//  Copyright © 2022 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"

NS_ASSUME_NONNULL_BEGIN

///
/// 前置摄像头： 只追踪人脸
/// 后置摄像头： 先识别框内是人体还是通用，如果不是人体就追通用。
///


/// 追踪结果状态
typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineResultState)
{
    
    INSFMGTrackerOnlineResultStateUnknown                = -1,
    
    INSFMGTrackerOnlineResultStateSuccess                =  0, ///< 追踪成功
    
    INSFMGTrackerOnlineResultStateRecovering             =  1, ///< 追踪recovering
    
    INSFMGTrackerOnlineResultStateFinish                 =  2, ///< 追踪完成 recovering恢复失败 重新画框追踪
    
    INSFMGTrackerOnlineResultStateFaild                  =  3, ///< 追踪错误 底层算法错误 【直接退出】
    
    INSFMGTrackerOnlineResultStateVaild                  =  4, ///< 追踪未准备
    
    INSFMGTrackerOnlineResultStateInput                  =  5, ///< 路径错误
    
    INSFMGTrackerOnlineResultStateTrack                  =  6, ///< 追踪器错误
    
    INSFMGTrackerOnlineResultStateDetect                 =  7, ///< 识别器错误
    
    INSFMGTrackerOnlineResultStateTrackArea              =  8, ///< 追踪区域错误 画框错误
    
    INSFMGTrackerOnlineResultStateError                  =  9, ///< 其他通错误
    
    INSFMGTrackerOnlineResultStateSpeculate              = 10, ///< 追踪成功 但是头是推测的
    
    INSFMGTrackerOnlineResultStateGestureRecognizing     = 11, ///< 手势识别中
    
    INSFMGTrackerOnlineResultStateGestureSuccess         = 12, ///< 手势识别成功
    
    INSFMGTrackerOnlineResultStateRecordTracker          = 13, ///< 录屏追踪准备中
 
    INSFMGTrackerOnlineResultStateSelect                 = 14, ///< 选择器错误
    
	 INSFMGTrackerOnlineResultStateRecordFinish            = 15, ///< 录屏追踪结果获取失败
	
    INSFMGTrackerOnlineResultStateDefault    =  INSFMGTrackerOnlineResultStateUnknown,
};


/// 旋转角度
typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineRotationAngle)
{
    
    INSFMGTrackerOnlineRotationAngleCounterClockwise90  =  -1, ///< 逆时针旋转90°
    
    INSFMGTrackerOnlineRotationAngleNone                =   0, ///< 不旋转
    
    INSFMGTrackerOnlineRotationAngleClockwise90         =   1, ///< 顺时针旋转90°

    INSFMGTrackerOnlineRotationAngleClockwise180        =   2, ///< 顺时针旋转180°
    
};

/// 追踪框类型
typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineTrackerRectType)
{
    INSFMGTrackerOnlineTrackerRectTypeUniversal          =   1, ///< 通用框
    
    INSFMGTrackerOnlineTrackerRectTypeFace               =   2, ///< 人脸框
    
    INSFMGTrackerOnlineTrackerRectTypePerson             =   3, ///< 人体框
    
    INSFMGTrackerOnlineTrackerRectTypeHead               =   4, ///< 人头框
    
    INSFMGTrackerOnlineTrackerRectTypePet                =   5, ///< 宠物框
    
    INSFMGTrackerOnlineTrackerRectTypeHorse				 	=   6, ///< 马儿框
    
    INSFMGTrackerOnlineTrackerRectTypeMultiProtagonist   =   7, ///# 群体追踪框/带主角
    
    INSFMGTrackerOnlineTrackerRectTypeMultiProtagonistGes=   8, ///# 群体追踪框 手势触发
};

/// 镜头类型
typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineCameraDirection)
{
    INSFMGTrackerOnlineCameraDirectionUNKNOWN            =   0,  ///< 无法判断 产品建议remake
    
    INSFMGTrackerOnlineCameraDirectionFRONT              =   1,  ///< 前摄
    
    INSFMGTrackerOnlineCameraDirectionBACK               =   2,  ///< 后摄
};

/// 追踪模式
typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineMode)
{
    INSFMGTrackerOnlineModeNormalTrack                    =   1,    ///# 普通追踪模式
    
    INSFMGTrackerOnlineModeGestureTrack                   =   2,    ///# 手势识别+追踪模式
    
    INSFMGTrackerOnlineModeGestureOnly                    =   3,    ///# 仅仅手势识别模式
    
    INSFMGTrackerOnlineModeRecordTrack                    =   4,    ///# 录屏追踪模式
    
    INSFMGTrackerOnlineModeRecordGestureTrack             =   5,    ///# 录屏追踪+手势识别模式
    
    INSFMGTrackerOnlineModeMultiProtagonist					 =   6,	  ///# attention:多人追踪-主角:不需要设置
    
    INSFMGTrackerOnlineModeMultiProtagonistGes				 =   7,	  ///# attention:多人追踪-手势进入:不需要设置
};

typedef NS_ENUM(NSInteger,INSFMGGestureTrackerMode)
{
    INSFMGGestureTrackerModeSingleTracker 					  =  1,
    
    INSFMGGestureTrackerModeMultiTracker						  =  2,
    
    INSFMGGestureTrackerModeAll								     =  3,
};

typedef NS_ENUM(NSInteger,INSFMGPetTrackerVersion)
{
    INSFMGPetTrackerVersionFirstPetGeneration    = 1,       ///# 第一代宠物追踪器
    
    INSFMGPetTrackerVersionSecondPetGeneration   = 2,       ///# 第二代宠物追踪器
};

typedef NS_ENUM(NSInteger,INSFMGTrackerOnlineGestureEvent)
{
    INSFMGTrackerOnlineGestureEventOther = 0,
    
    INSFMGTrackerOnlineGestureEventPalm  = 1,
    
    INSFMGTrackerOnlineGestureEventV	  = 2,
    
    INSFMGTrackerOnlineGestureEventL	  = 3,
};

typedef NS_ENUM(NSInteger, INSFMGTrackerOnlineLightTrackType)
{
    
    INSFMGTrackerOnlineLightTrackTypeNormal              = 0,
    
    INSFMGTrackerOnlineLightTrackTypeLightIou            = 1,
    
    INSFMGTrackerOnlineLightTrackTypeLightTempLate       = 2,
    
    INSFMGTrackerOnlineLightTrackTypeFirstGeneration     = 3,
    
    INSFMGTrackerOnlineLightTrackTypeDefault             = INSFMGTrackerOnlineLightTrackTypeNormal,
};


/// 多人追踪结果返回 <不需要 NSCopy、NSCoding等协议>
@interface INSMultiPersonArray : NSObject

@property CGRect headRect;

@property bool isLead;
                      
@end

///---------------------------------------------------------------------------------///

/// 追踪结果返回
@interface INSFMGTrackerOnlineResult : NSObject

@property (nonatomic) CGRect PTZTrackRoi;                           ///# 返回框的数据 用于给发送给云台追踪

@property (nonatomic) CGRect AppVisuaRoi;                           ///# 返回用于显示的的数据 用于给App显示的数据

@property (nonatomic) CGRect TelePtzRoi;                           ///# 返回框的数据 经过了广角到长焦映射后的PTZ框

@property (nonatomic) CGRect DelayTrackRoi;                         ///# 给移动延时使用的追踪框 - 追踪直出

@property (nonatomic) INSFMGTrackerOnlineTrackerRectType recttype;  ///# 追踪框的类型

@property (nonatomic) INSFMGTrackerOnlineResultState resultState;  ///# 本次追踪的状态值

@property (nonatomic) double resizeTimeCost;                       ///# resize消耗的时间[性能测试使用]

@property (nonatomic) double bvaTrackTimeCost;                     ///# fcp+bva消耗的时间[性能测试使用]

@property (nonatomic) double maxFaceIOA;                           ///# 前置人脸IOA [测试使用]

@property (nonatomic) NSMutableArray<INSMultiPersonArray *>* multiPersonlArray;	///# 多人追踪现实框

//@property (nonatomic) bool isPLAM;                                 ///# [deprecated] 手势识别的状态  false - ing / true - finish

@property (nonatomic) INSFMGTrackerOnlineGestureEvent gestureEvent;

- (instancetype) initResultDefault;
                  
@end


/// 追踪初始化参数
@interface INSFMGTrackerConfiguration : NSObject

//@property (nonatomic, copy) NSString * modelPath;                ///< 必须配置路径 模型路径            [coreMediaLibrary manage]

//@property (nonatomic, copy) NSString * cfgPath;                  ///< 必须配置路径 cfg.json路径        [coreMediaLibrary manage]

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    // 保存模型ID和路径的数组

@property (nonatomic) NSInteger frameInterval;             ///< 抽帧的倍数，目前抽帧逻辑在IOS层做掉了 这个值不一定有用

@property (nonatomic, copy) NSString * cacheImageDir;            ///< 缓存目录 存放在中间tracker图片

@property (nonatomic) int width;                           ///< 缩放后的宽值 先写默认值 后续修改 TODO:

@property (nonatomic) int height;                          ///< 缩放后的高值 先写默认值 后续修改 TODO:

@property (nonatomic) bool fmgDebug;                       ///< 是否将中间数据写入缓存

@property (nonatomic) bool isFrontCamera;                  ///< 是否前置摄像头，决定追踪类型

@property (nonatomic) bool isFastTrack;                    ///< 是否快速追踪(后摄快速追踪赋值)

@property (nonatomic) bool isHoldBackTracker;              ///< 是否倒立追踪(FMG云台倒持追踪)

@property (nonatomic) double recovertime;                  ///< 手动设置人体追踪时 recovertime时间 / ms 人体追踪才生效

@property (nonatomic) double horseRecovertime;			  		/// 手动设置马术追踪的 recovertime 时间 / 仅马术追踪时才会生效

@property (nonatomic) INSFMGTrackerOnlineRotationAngle rotationAngle;   ///< 旋转角度枚举值 横屏追踪处理

@property (nonatomic) INSFMGTrackerOnlineMode trackermode; ///< 追踪模式

@property (nonatomic) bool first_success;                  ///< 第一次SUCCESS_GESTURE是否发生

@property (nonatomic) bool isMobileDelay;                  ///< 是否是移动延时模式

@property (nonatomic) bool isSaveImage;                    ///< 是否开启存图

@property (nonatomic) long intervalMs;                     ///< 录屏追踪算法调试接口[用于不同的云台速度]

@property (nonatomic) bool isReverse;                      ///< 录屏追踪 云台极限反向

@property (nonatomic) bool isHorseEnhance;				 		/// 马术追踪- 马儿识别高优先级 注意打开时机

@property (nonatomic) float multiFrontAraeRatio;				/// # the Multitracker app rect and algo head rect ioa ratio adjust value 0.6f

@property (nonatomic) bool isCloseMultiTrack;					/// # close the multitracker attention set 


//@property (nonatomic) bool isUseLightIouTrack;					/// # the other tracker way for person

@property (nonatomic) INSFMGTrackerOnlineLightTrackType lightType;  /// #  person track for app to choose which one

@property (nonatomic) INSFMGGestureTrackerMode gestureTrackerMode;	/// #the gesture tracker mode

@property (nonatomic) bool closeKeyPointModel;                      /// #关闭关键点检 keypoint 模型

@property (nonatomic) bool smoothPtz;                               /// #平滑相关开发，需要app自行设置

@property (nonatomic) INSFMGPetTrackerVersion petTrackerVersion;

@end

/// 录屏追踪初始化结果返返回
@interface INSFMGTrackerOnlineRecordResult : NSObject

@property (nonatomic) CGRect UIAvaiableArea;                            ///< 剔除遮挡后的可用区域 归一化后的位置

@property (nonatomic) INSFMGTrackerOnlineCameraDirection direction;     ///< 判断前后摄

@property (nonatomic) INSFMGTrackerOnlineResultState resultState;        ///< 录屏追踪结果

@end


NS_ASSUME_NONNULL_END
