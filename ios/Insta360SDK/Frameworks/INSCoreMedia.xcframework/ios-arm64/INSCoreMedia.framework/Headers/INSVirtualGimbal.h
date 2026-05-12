#import "INSLookHerePoint.h"
#import "INSScreenRecorder.h"
#import "INSGamePlayRecorder.h"
#import "INSVideoAsset.h"
#import "INSScreenRecorderModel.h"
#import "INSRuntimeStabilizer.h"
#import "INSGimbalDataFrame.h"

NS_ASSUME_NONNULL_BEGIN

@class INSQuatItem;

/**
 * 虚拟云台数据管理类，可以通过文件尾数据获取追踪、打点、前进方向三种数据
 */
typedef void (^INSVirtualGimbalProgressCallback)(float progress);

@interface INSVirtualGimbal : NSObject
/// totalTimeMs不能从metaData里面获取，针对多段素材bmg底层没有做合并，获取的只是第一段视频的时长，因此需要app传入
- (instancetype)initWithAsset:(INSAsset*)asset
                        stabilizer:(INSStabilizer*)stabilizer
                       totalTimeMs:(UInt32)totalTimeMs;

/// 虚拟云台进阶版2提供的初始化接口，asset基础类，为了适配 cloud asset，同时app传入下载的 “全防四元数” 用于和 “虚拟云台四元数” 做融合
- (instancetype)initWithAsset:(INSAsset*)asset
                   stillArray:(NSArray<INSQuatItem *> *)stillArray
                  totalTimeMs:(UInt32)totalTimeMs;

/// 虚拟云台进阶版3提供了初始化接口，需要传入每一帧的fov、distance、欧拉角等信息，其中欧拉角数据是已经融合了全放四元数后的数据，不再需要通过文件尾解析虚拟云台数据了
/// asset：文件尾数据
/// gimbalFrames：虚拟云台帧视角数据
- (instancetype)initWithDownloadGimbalData:(INSAsset*)asset
                              gimbalFrames:(NSArray<INSGimbalDataFrame *> *)gimbalFrames;

- (bool)parseGimbalData:(INSVirtualGimbalProgressCallback)progressCallback;

- (void)cancelGimbalProcess;

- (nullable NSArray<INSScreenRecorder*>*)getSmartTrackRecorders;

- (nullable NSArray<INSScreenRecorder*>*)getFreeCaptureRecorders;

- (nullable NSArray<INSScreenRecorder*>*)getPivotPointRecorders;

- (nullable NSArray<INSScreenRecorder*>*)getViewPointTransRecorders;

/// app 需要注意这里有两个获取游戏数据的接口
/// 原因是：
/// 1. 因为之前文件尾的game数据有一个单独的type类型，所以返回INSGamePlayRecorder数组，包了一层INSScreenRecorder结构
/// 2. 但是云下载的数据找【刘东杰】确认是没有游戏类型type这个字段的，所以返回给app的是INSScreenRecorder数组
/// 所以针对方案3需要调用【getGameRecorders】接口，针对其他文件尾的方案调用【getGamePlayRecorders】接口
- (nullable NSArray<INSScreenRecorder*>*)getGameRecorders;
- (nullable NSArray<INSGamePlayRecorder*>*)getGamePlayRecorders;

@end

NS_ASSUME_NONNULL_END

