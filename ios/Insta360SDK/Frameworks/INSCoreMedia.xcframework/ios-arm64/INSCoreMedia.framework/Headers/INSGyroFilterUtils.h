//
//  INSGyroFilterUtils.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/2/13.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSRenderModelType.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@class INSAsset;
@class INSDisplay;
@class INSGyroFilterRecorder;
@class INSStabilizer;
@class INSProjectionInfo;
@class INSLookHerePoint;
@class INSScreenRecorder;
@class INSDisplay;
@class INSDisplayConfigManager;

@interface INSQuatItem : NSObject
@property (nonatomic) double srcTimeMs;
@property (nonatomic) GLKQuaternion orientation;
@end

@interface INSGyroFilterUtils : NSObject

/// stablizier 目前支持传入 RuntimeStablizier
/// defaultFacing，通过 INSRenderModelType的(INSRenderModelCameraFace)getBMGDefaultCameraFace
///
/// initialInfo（初始信息配置）
///
/// 非fpv模式，只需要有fov/distance信息即可。因为防抖数据内部只有（yaw/pitch/roll）
/// fpv模式，需要一个初始视角 fov/distance/quat，那么下面的startMs要为当前时刻视角的时间戳
///
/// horizonOn 表示fpv模式的水平矫正开关

+ (INSGyroFilterRecorder * __nullable)getDirectional:(INSStabilizer *)stablizier
                        defaultFacing:(INSRenderModelCameraFace)defaultFacing
                       projectionInfo:(INSProjectionInfo *)initialInfo
                            horizonOn:(bool)horizonOn
                              startMs:(double)startMs
                                endMs:(double)endMs;


/// 优先使用offsetV6，其次是offsetV3、offsetV2、offsetV1
/// 如果offset中查找不到，则默认方向为 INSRenderModelCameraFaceRight
+ (INSGyroFilterRecorder * __nullable)getCloudDirectional:(NSArray<INSQuatItem *> *)quatItems
                                           defaultFacing:(INSRenderModelCameraFace)defaultFacing
                                         projectionInfo:(INSProjectionInfo *)initialInfo
                                                startMs:(double)startMs
                                                  endMs:(double)endMs;

/// 优先使用offsetV6，其次是offsetV3、offsetV2、offsetV1
/// 如果offset中查找不到，则默认方向为 INSRenderModelCameraFaceRight
+ (INSRenderModelCameraFace)getDefaultFacing:(NSString *)offset;


/// 测试函数
/// 防抖类型为非still时，才会有directional filter的数据
/// 使用此函数可以对比，云端的传过来的防抖四元素
+ (NSArray<INSQuatItem *> * __nullable)getDirectional:(INSStabilizer *)stablizier;


/// 通过打点区间和低视角，生成一个recoder
/// 调用此函数之后，打点区间的视角，应该由新生成的 recorder 来替代
/// recorder存放的是已经平滑的结果，因此recorder内部不用平滑
/// 提前生成，内部使用srcTime操作，变速的处理仍然放在multipleAnimationV2
/// @param display 屏幕的display 里面记录了比例/是否去畸变等等信息
/// @param manager 目前新页面里面记录了所有的比例曲线 可以通过display
+ (INSScreenRecorder * __nullable)makeRecorderWithPoints:(NSArray<INSLookHerePoint *> *)lookHerePoints gyroFilterRecorder:(INSGyroFilterRecorder *)gyroRecorder display:(INSDisplay*)display displayConfigManager:(INSDisplayConfigManager*)manager;


/// 通过打点区间生成一个recorder
/// recorder存放的是已经平滑的结果，因此recorder内部不用平滑
/// 提前生成，内部使用srcTime操作，变速的处理仍然放在multipleAnimationV2
/// @param display 屏幕的display 里面记录了比例/是否去畸变等等信息
/// @param manager 目前新页面里面记录了所有的比例曲线 可以通过display
+ (INSScreenRecorder * __nullable)makeRecorderWithPoints:(NSArray<INSLookHerePoint *> *)lookHerePoints display:(INSDisplay*)display displayConfigManager:(INSDisplayConfigManager*)manager;;


+ (BOOL)upgradeOldZdirectionEditData:(INSGyroFilterRecorder *)gyroRecorder lookherePoint:(INSLookHerePoint *)lookherePoint;

+ (BOOL)upgradeOldZdirectionEditData:(INSGyroFilterRecorder *)gyroRecorder recorder:(INSScreenRecorder *)recorder;
@end

NS_ASSUME_NONNULL_END
