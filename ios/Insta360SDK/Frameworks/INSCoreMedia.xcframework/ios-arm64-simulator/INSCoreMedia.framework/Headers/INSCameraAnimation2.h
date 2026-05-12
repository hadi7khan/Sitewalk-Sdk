//
//  INSCameraAnimation2.h
//  INSCoreMedia
//
//  Created by moonstar on 2025/4/1.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSUniTransResult.h>
#import <INSCoreMedia/INSAnimationRecorder.h>
#import "INSDisplayConfigManager.h"
NS_ASSUME_NONNULL_BEGIN
@class INSTimeScale;


///@brief: INSCameraAnimation2 是INSCameraAnimation的copy 文件 ，本质上他承接的是新的页面下 全景1.0 + 运镜animation 从bva 按照 9:16的比例
///       获取上来的数据，此时内部的所有数据都按照9：16进行存储的操作 ｜ ps ⚠️ 旧版本内部存储的数据是1:1 ，且切比例的时候是用非常规的方法
///       但是内部持有的C++数据类- cameraAnimaion 还是共有一份


@interface INSCameraAnimation2 : NSObject<INSPlugableAnimation, NSSecureCoding>



@property (nonatomic, strong) INSFovInterpCurveTool * fovInterpCurveTool;       /// 不会序列化 仅仅初始化的时候持有



/// @brief initWithAnimationInfo 通过 INSUniTransResult 来初始化动画类 适配到fov平滑曲线上去
/// @param uniTransResult 底层转换上来的结果 -- 我理解的应改是通过keeper转换上来的
/// @param ifSmoothBezier 是否需要平滑曲线
/// @param fovInterpCurve fov曲线工具 比较特殊 【需要app强制传9:16 / 去畸变关的曲线工具下来】 - 因为底下直出的就是9:16的数据 - 不能为nil 
/// @param manager 这里面会有各种display下的数据
- (nullable instancetype)initWithAnimationInfo:(INSUniTransResult*) uniTransResult
                                ifSmoothBezier:(BOOL)ifSmoothBezier
                                fovInterpCurve:(INSFovInterpCurveTool* _Nullable)fovInterpCurve
                                       manager:(INSDisplayConfigManager * _Nullable)manager;


- (nullable instancetype)initWithAnimationInfo:(INSUniTransResult*) uniTransResult
                                ifSmoothBezier:(BOOL) ifSmoothBezier;



// app 将manager设置下来 底层对animation重建
-(void)setDisplayConfigManager:(INSDisplayConfigManager*)manager  screenDisplay:(INSDisplay*)screenDisplay;

/// @brief  获取运镜中变速相关信息
- (NSArray<INSTimeScale*>*) getTimeScales;

/// @brief 获取动画当前所有关键帧的时间，后续可基于这个时间调用 fetchAnimatedProjection 接口获取平滑后的关键帧信息
- (NSArray*) getKeyFrameTime;

/// @brief 获取动画中的一些基础信息
- (INSUniTransBasicInfo*) getUniTransBasicInfo;

/// @brief 获取新的运镜时长对应的运镜结束时间
- (double) getEndTimeMsByDurationMs:(double) durationMs;

/// @brief 获取新的运镜时长对应的运镜开始时间
- (double) getStartTimeMsByDurationMs:(double) durationMs;

/// @brief 获取的是运镜中原生关键帧信息，即未经过平滑的关键帧信息
- (NSArray<INSUniTransCameraInfo*>*) getUniTransCameraInfo;

// @brief 修改关键帧的接口，函数返回 false 表示修改关键帧失败
// @param cameraInfo 关键帧信息
// @param isNeedInheritOverallOffsetInfo 是否需要继承偏移
//                                       如果是getUniTransCameraInfo 获取上来的点未修改，此时说明需要继承偏移         填true
//                                       如果是修改关键帧的点，此时是从render上拿出来的， 此时说明不需要继承偏移        填false
- (bool) setUniTransCameraInfo:(INSUniTransCameraInfo*) cameraInfo isNeedInheritOverallOffsetInfo:(bool)isNeedInheritOverallOffsetInfo;

/// @brief 新增关键帧的接口，需要确保新增关键帧的 frameId 和 timeRatio 与原来的关键帧不相同，函数返回 false 表示新增关键帧失败
- (bool) addUniTransCameraInfo:(NSArray<INSUniTransCameraInfo*>*) cameraInfoArr;

/// @brief 设置运镜的开始时间，单位为毫秒
- (BOOL) setBeginPosition:(double) timeMs;

/// @brief 设置运镜的结束时间，单位为毫秒
- (BOOL) setEndPosition:(double) timeMs;

/// @brief 将对象所保存的运镜信息写出成 json 文件的接口，入参为文件写出路径
- (int) writeIntoFile:(NSString*) path;

- (void)setDisplay:(INSDisplay *)display;

@end

NS_ASSUME_NONNULL_END

