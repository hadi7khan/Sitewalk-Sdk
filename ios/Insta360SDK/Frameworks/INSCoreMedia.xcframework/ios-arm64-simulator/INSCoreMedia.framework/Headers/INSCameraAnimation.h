//
//  INSCameraAnimation.h
//  INSCoreMedia
//
//  Created by fwx on 2023/12/8
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSUniTransResult.h>
#import <INSCoreMedia/INSAnimationRecorder.h>
#import "INSDisplayConfigManager.h"



NS_ASSUME_NONNULL_BEGIN
@class INSTimeScale;


@interface INSCameraAnimation : NSObject<INSPlugableAnimation, NSSecureCoding>

@property (nonatomic, strong) INSFovInterpCurveTool * fovInterpCurveTool;       /// 不会序列化 仅仅初始化的时候持有

// 通过 INSUniTransResult 来初始化动画类 适配到fov平滑曲线上去
// @brief : fovInterpCureve需要强制传入1:1的曲线
- (nullable instancetype)initWithAnimationInfo:(INSUniTransResult*) uniTransResult
                                ifSmoothBezier:(BOOL) ifSmoothBezier
                                fovInterpCurve:(INSFovInterpCurveTool* _Nullable)fovInterpCurve
                                       manager:(INSDisplayConfigManager * _Nullable)manager;

// 通过 INSUniTransResult 来初始化动画类
- (nullable instancetype)initWithAnimationInfo:(INSUniTransResult*) uniTransResult
                         ifSmoothBezier:(BOOL) ifSmoothBezier;



// app 将manager设置下来 底层对animation重建
-(void)setDisplayConfigManager:(INSDisplayConfigManager*)manager  screenDisplay:(INSDisplay*)screenDisplay;

// 获取运镜中变速相关信息
- (NSArray<INSTimeScale*>*) getTimeScales;

// 获取动画当前所有关键帧的时间，后续可基于这个时间调用 fetchAnimatedProjection 接口获取平滑后的关键帧信息
- (NSArray*) getKeyFrameTime;

// 获取动画中的一些基础信息
- (INSUniTransBasicInfo*) getUniTransBasicInfo;

// 获取新的运镜时长对应的运镜结束时间
- (double) getEndTimeMsByDurationMs:(double) durationMs;

// 获取新的运镜时长对应的运镜开始时间
- (double) getStartTimeMsByDurationMs:(double) durationMs;

// 获取的是运镜中原生关键帧信息，即未经过平滑的关键帧信息
- (NSArray<INSUniTransCameraInfo*>*) getUniTransCameraInfo;

// @brief 修改关键帧的接口，函数返回 false 表示修改关键帧失败
// @param cameraInfo 关键帧信息
// @param isNeedInheritOverallOffsetInfo 是否需要继承偏移
//                                       如果是getUniTransCameraInfo 获取上来的点，此时说明需要继承偏移         填true
//                                       如果是修改关键帧的点，此时是从render上拿出来的， 此时说明不需要继承偏移  填false
- (bool) setUniTransCameraInfo:(INSUniTransCameraInfo*) cameraInfo isNeedInheritOverallOffsetInfo:(bool)isNeedInheritOverallOffsetInfo;;

// 新增关键帧的接口，需要确保新增关键帧的 frameId 和 timeRatio 与原来的关键帧不相同，函数返回 false 表示新增关键帧失败
- (bool) addUniTransCameraInfo:(NSArray<INSUniTransCameraInfo*>*) cameraInfoArr;

// 设置运镜的开始时间，单位为毫秒
- (BOOL) setBeginPosition:(double) timeMs;

// 设置运镜的结束时间，单位为毫秒
- (BOOL) setEndPosition:(double) timeMs;

// 将对象所保存的运镜信息写出成 json 文件的接口，入参为文件写出路径
- (int) writeIntoFile:(NSString*) path;

- (void)setDisplay:(INSDisplay *)display;

@end

NS_ASSUME_NONNULL_END
