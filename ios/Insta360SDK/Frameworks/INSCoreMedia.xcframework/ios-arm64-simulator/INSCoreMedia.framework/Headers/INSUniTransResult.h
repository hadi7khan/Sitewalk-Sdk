//
//  INSUniTransResult.h
//  INSCoreMedia
//
//  Created by fwx on 2023/12/8
//  Copyright © 2020 insta360. All rights reserved.
//

#ifndef TRANS_RESULT_H
#define TRANS_RESULT_H

#import <Foundation/Foundation.h>
#import "INSScreenRecorder.h"
#import "INSTargetKeeper.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSGeneAnimationErrorCode) {
    INSGeneAnimationErrorCodeSuccess = 0,                 // 正常
    INSGeneAnimationErrorCodeIllegalTargetKeeper = -1,    // 非法的 Keeper
    INSGeneAnimationErrorCodeMajorIdNotExist = -2,        // 主目标 ID 不存在
    INSGeneAnimationErrorCodeSceneIdNotExist = -3,        // 场景 ID 不存在
    INSGeneAnimationErrorCodeForwardIdNotExist = -4,      // 前进方向 ID 不存在
    INSGeneAnimationErrorCodeMinorIdNotExist = -5,        // 次目标 ID 不存在
    INSGeneAnimationErrorCodeSearchMinorFailed = -6,      // 搜寻符合条件的次目标失败
    INSGeneAnimationErrorCodeCreateAnimationFailed = -7,  // 生成推荐运镜失败
    INSGeneAnimationErrorCodeStartTrimTimeIllegal = -8,   // trim 运镜的开始时间非法
    INSGeneAnimationErrorCodeEndTrimTimeIllegal = -9,     // trim 运镜的结束时间非法
    INSGeneAnimationErrorCodeApplyAnimationFailed = -10,  // 运镜失败
    INSGeneAnimationErrorCodeInterpolationFailed = -11,   // pps 平滑插值失败
    INSGeneAnimationErrorCodeCutProposalPanoFailed = -12, // 裁剪主 pps 失败
    INSGeneAnimationErrorCodeFilterOrSceneInvalid = -13,  // 非法的 filter 名称或者 scene 名称
    INSGeneAnimationErrorCodeSequenceToProposalPanoFailed = -14,  // 追踪序列转 ProposalPano 失败
    INSGeneAnimationErrorCodeJsonTemplateEmpty = -15,     // json 模板为空
};


@interface INSTimeScaleConfig : NSObject<NSSecureCoding>

@property (nonatomic) double startTime;
@property (nonatomic) double endTime;
@property (nonatomic) double factor;

-(instancetype)initWithStartTime:(double)startTime endTime:(double)endTime factor:(double)factor;

@end

@interface INSUniTransVideoInfo : NSObject

- (instancetype) initWithVideoName:(NSString*)videoName width:(int)width height:(int)height fps:(double)fps;

@property (nonatomic, copy) NSString* videoName;        // 视频名称
@property (nonatomic) int width;                  // 主码流展开成2:1全景图的宽，例如 4k 视频填 7680
@property (nonatomic) int height;                 // 主码流展开成2:1全景图的高，例如 4k 视频填 3840
@property (nonatomic) double fps;                 // 主码流视频帧率

@end


@interface INSUniTransBasicInfo : NSObject<NSSecureCoding>

- (instancetype) initWithVideoName:(NSString*)videoName transName:(NSString*)transName filterName:(NSString*)filterName sceneName:(NSString*)sceneName transGroup:(NSString*)transGroup startTime:(double)startTimestampMs endTime:(double)endTimestampMs durationMinMs:(double)durationMinMs durationMaxMs:(double)durationMaxMs;

@property (nonatomic, copy) NSString* videoName;        // 视频名称
@property (nonatomic, copy) NSString* transName;        // 运镜名称
@property (nonatomic, copy) NSString* filterName;       // filter 名称
@property (nonatomic, copy) NSString* sceneName;        // scene 名称
@property (nonatomic, copy) NSString* transGroup;       // 运镜分组
@property (nonatomic, copy) NSString* templateJson;     // 模板 json
@property (nonatomic) double startTimestampMs;    // 运镜的开始时间
@property (nonatomic) double endTimestampMs;      // 运镜的结束时间
@property (nonatomic) double durationMinMs;       // 运镜适用的最小时长
@property (nonatomic) double durationMaxMs;       // 运镜适用的最大时长

@end


@interface INSUniTransObjectInfo : NSObject<NSSecureCoding>

- (instancetype) initWithTimeRatio:(double)timeRatio frameId:(NSString*)frameId;

- (instancetype) initWithTimeRatio:(double)timeRatio frameId:(NSString*)frameId yaw:(double)yaw pitch:(double)pitch roll:(double)roll;

@property (nonatomic) double timeRatio;           // 时间比例，0 ~ 1
@property (nonatomic, copy) NSString* frameId;          // 唯一性标识，不可重复，可自定义
@property (nonatomic) double yaw;                 // 0 ~ 360°
@property (nonatomic) double pitch;               // 0 ~ 360°
@property (nonatomic) double roll;                // 0 ~ 360°
@property (nonatomic) GLKQuaternion orientation;  // 方向四元数
@property (nonatomic) double preRoll;             // 0 ~ 360°

@end


@interface INSUniTransCameraInfo : INSUniTransObjectInfo

- (instancetype) initWithTimeRatio:(double)timeRatio frameId:(NSString*)frameId fov:(double) fov distance:(double) distance;

- (instancetype) initWithTimeRatio:(double)timeRatio frameId:(NSString*)frameId yaw:(double)yaw pitch:(double)pitch roll:(double)roll fov:(double) fov distance:(double) distance;
 
@property (nonatomic) double fov;          // xfov, (0, 180°)
@property (nonatomic) double distance;     // (0, 800)

- (NSString*) toString;

@end

@interface INSUniTransCameraTransition : NSObject<NSSecureCoding>

- (instancetype) initWithFromState:(NSString*)fromState toState:(NSString*)toState andBezierCubic:(NSArray<NSNumber*>*) bezierCubic;
 
@property (nonatomic, copy) NSString* fromState;
@property (nonatomic, copy) NSString* toState;
@property (nonatomic, copy, nullable) NSArray<NSNumber*>* bezierCubic;

@end

@interface INSUniTransAlphaTransition : NSObject<NSSecureCoding>

- (instancetype) initWithDuration:(double)duration transitionFile:(NSString*)transitionFile;
 
@property (nonatomic) double duration;
@property (nonatomic, copy) NSString* transitionFile;

@end


@interface INSUniTransResult : NSObject <NSSecureCoding>

@property (nonatomic, strong) NSArray<INSTimeScaleConfig*>* timeScaleConfig;

// 获取运镜中的基础信息
- (INSUniTransBasicInfo*) getUniTransBasicInfo;

// 将对象所保存的运镜信息写出成 json 文件，参数为待写出文件路径
- (int) writeIntoFile:(NSString*) path;

/*
 暂时废弃的接口

// 获取运镜中原生关键帧的信息，即未经过平滑的关键帧信息
- (NSArray<INSUniTransCameraInfo*>*) getUniTransCameraInfo;

// 新增关键帧的接口，需要确保新增关键帧的 frameId 和 timeRatio 与原来的关键帧均不相同，函数返回 false 表示新增关键帧失败
- (bool) addUniTransCameraInfo:(NSArray<INSUniTransCameraInfo*>*) cameraInfoArr;

// 删除关键帧的接口，通过指定 frameId 来删除关键帧，需要确保所输入的 frameId 确实存在，否者函数返回 false，表示删除关键帧失败
- (bool) delUniTransCameraInfo:(NSArray<NSString*>*) frameIdArr;

 */

@end


@interface INSUniTransResultWrap : NSObject

// 保存运镜的数组
@property (nonatomic, strong) NSArray<INSUniTransResult*>* uniTransResultArr;

// 运镜是否成功生成的的错误码
@property (nonatomic) INSGeneAnimationErrorCode code;

@end

@interface INSUniTransResultGene : NSObject

/*
  函数说明：加密模板初始化接口
  参数说明：json_template_dir： 加密模版 json 根路径
           use_random： 指定是否使用随机运镜，推荐设为 false
           use9To16：是否需要转换成9:16的运镜fov 注意⚠️：如果是进入到旧数据的/旧版本的INSCameraAnimation  ： 填false
                                                       如果是进入到新数据的/新版本的INSCameraAnimation2 :  填true
 */
- (instancetype) initWithTargetKeep:(nullable INSAutoPanoCutTargetKeeper*) targetKeep
                 andJsonTemplateDir: (NSString*) json_template_dir
                     andBeuseRandom: (bool) use_random
                           use9To16: (bool) use9To16;
/*
  函数说明：有结构化数据的通用运镜生成接口
  参数说明：uniTransMaterial： 保存 proposal 对应 id 的类，这里只需要配置 major id
          jsonPath: 单个通用运镜模板的 json 路径
          startTrimMs: trim 开始时间，单位为毫秒
          durationMs: 通用运镜的推荐时长
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul:(int) majorID jsonPath:(NSString*) jsonPath startTrimMs:(double) startTrimMs durationMs:(double) durationMs;

/*
  函数说明：无结构化数据的通用运镜生成接口
  参数说明：lookHerePoint： 用户的打点
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          durationMs: 通用运镜的推荐时长
          aspect: 当前屏幕显示的分辨率
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul2:(INSLookHerePoint*) lookHerePoint videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath durationMs:(double) durationMs aspect:(double) aspect;

/*
  函数说明：无结构化数据的通用运镜 trim 接口
  参数说明：lookHerePoint： 用户的打点
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          endTrimMs: trim 结束时间，单位为毫秒
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getTrimGeneralUniTransResul2:(INSLookHerePoint*) lookHerePoint videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath endTrimMs:(double) endTrimMs aspect:(double) aspect;

/*
  函数说明：推荐运镜生成接口
  参数说明：uniTransMaterial： 保存 proposal 对应 id 的类
          如果跑了 filter 算法，filter_name 和 scene_name 由 filter 算法后输出，否则传空字符串
          startTrimMs: trim 开始时间，单位为毫秒
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getUniTransResul:(int) majorID filterName:(NSString*) filterName sceneName:(NSString*) sceneName startTrimMs:(double) startTrimMs;

/*
  函数说明：推荐运镜 trim 接口
  参数说明：uniTransMaterial: 为调用 getUniTransResul 生成待 trim 运镜的 INSUniTransMaterial 类对象
          originalResult: 待裁剪运镜
          startTrimMs: trim 开始时间，单位为毫秒
          endTrimMs: trim 结束时间，单位为毫秒
  注意事项：1、开始时间、结束时间需要在运镜主 proposal 对应的时间区间内
          2、只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
             才表明函数运行成功，uniTransResultArr 保存着 trim 后的运镜，且只有一个 trim 后的运镜
 */
- (INSUniTransResultWrap*) getTrimUniTransResul:(int) majorID originalResult:(INSUniTransResult*) originalResult startTrimMs:(double) startTrimMs endTrimMs:(double) endTrimMs;


/*
  函数说明：里镜头/外镜头/用户自定义打点生成运镜接口
  参数说明：lookHerePoint： 用户的打点
          forwardRecord： 前进方向追踪信息
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          durationMs: 通用运镜的推荐时长
          aspect: 当前屏幕显示的分辨率
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul3:(INSLookHerePoint*) lookHerePoint forwardRecord:(nullable INSScreenRecorder*) forwardRecord videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath durationMs:(double) durationMs aspect:(double) aspect;

/*
  函数说明：前进方向/自拍视角生成运镜接口
  参数说明：majorRecord： 前进方向/自拍视角追踪信息
          forwardRecord： 前进方向追踪信息
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          durationMs: 通用运镜的推荐时长
          aspect: 当前屏幕显示的分辨率
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul4:(INSScreenRecorder*) majorRecord forwardRecord:(nullable INSScreenRecorder*) forwardRecord videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath startTimeMs:(double) startTimeMs durationMs:(double) durationMs aspect:(double) aspect;

/*
  函数说明：里镜头/外镜头/用户自定义打点生成运镜接口2
  参数说明：lookHerePoint： 用户的打点
          forwardSequence： 前进方向追踪信息
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          durationMs: 通用运镜的推荐时长
          aspect: 当前屏幕显示的分辨率
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜，只有一个运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul5:(INSLookHerePoint*) lookHerePoint forwardTrackerSequence:(nullable INSTrackerSequence*) forwardSequence videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath durationMs:(double) durationMs aspect:(double) aspect;

/*
  函数说明：前进方向/自拍视角生成运镜接口2
  参数说明：majorSequence： 前进方向/自拍视角追踪信息
          forwardSequence： 前进方向追踪信息
          videoInfo：其他所需的视频信息
          jsonPath: 单个通用运镜模板的 json 路径
          durationMs: 通用运镜的推荐时长
  注意事项：只有当结果 INSUniTransResultWrap 中 code 为 INSGeneAnimationErrorCodeSuccess
          才表明函数运行成功，uniTransResultArr 才保存着推荐的运镜，只有一个运镜
 */
- (INSUniTransResultWrap*) getGeneralUniTransResul6:(INSTrackerSequence*) majorSequence forwardSequence:(nullable INSTrackerSequence*) forwardSequence videoInfo:(INSUniTransVideoInfo*) videoInfo jsonPath:(NSString*) jsonPath startTimeMs:(double) startTimeMs durationMs:(double) durationMs;

@end


NS_ASSUME_NONNULL_END

#endif
