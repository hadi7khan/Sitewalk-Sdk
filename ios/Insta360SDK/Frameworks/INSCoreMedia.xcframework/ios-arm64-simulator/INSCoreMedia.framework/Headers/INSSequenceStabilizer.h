//
//  INSSequenceStabilizer.h
//  INSCoreMedia
//
//  Created by 那强 on 2021/11/3.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSStabilizer.h"
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@class INSIdxTimed;
@class INSAsset;
@class INSVideoAsset;
@class INSMediaGyroRoll;
@interface INSSequenceStabilizer : INSStabilizer

@property (nonatomic, readonly) INSAsset * asset;

/// 初始化的入参，如缓存、是否从流式加载、防抖模式，通过属性配置
@property (nonatomic, readonly) INSStabilizerParam *param;



- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithAsset:(INSAsset *)asset param:(INSStabilizerParam *)param;

/// 同步接口，功能和行为与带回调的版本相同，只是没有回调信息抛出，建议用带回调的接口
- (nullable NSError *)loadData;

/// 同步接口，如果readInStreamMode下，则每次成功加载streamBatchCount大小的陀螺仪数据是，都会抛出一次progressHandler. 如果非readInStreamMode，则无论脱落数据多大，都会只的加载完毕后，调用一次
- (nullable NSError *)loadData:(nullable void (^) (NSUInteger loadedSize, NSUInteger totalSize))progressHandler;

- (void)cancelLoad;

@end


@interface INSSequenceStabilizer (Cache)

/// 获取缓存数据，下一次初始化的时候，可以通过INSStabilizerParam传入
- (nullable NSData *)getSerializedStabilizerCache;

/// 获取第二路Stabilizer的缓存数据（如果有），可以通过INSStabilizerParam传入
- (nullable NSData *)getSerializedSecStabilzierCache;

///  获取子弹时间Stabilizer的缓存数据j
- (nullable NSData *)getSerializedBulletTimeStabilizerCache;

@end

@interface INSSequenceStabilizer (Configuration)

/// 如果配置防抖模式、配置autofov，以及单鱼眼、广角模式使用的fov、distance等参数，以及精准时间戳， 都通过这个接口，这个接口一旦被调用，都会调用内部commit操作，这是一个耗时操作，尽量减小调用次数一次配置齐全。
/// 每次配置，需要把dynamicParam配置齐全，如：只有fov进行了改动，也需要对offset赋值
- (void)setDynamicValuesWithDynamicParam:(INSStabilizerDynamicParam *)dynamicParam;

/// 一些状态如防抖模式通过这个参数查看，随着初始化，这个属性会被创建出来，并且将在INSStabilizerParam中出现的属性、但后期支持动态修改的属性定义该变量中，且给予初始值。
- (INSStabilizerDynamicParam *)dynamicParam;

/// extra metadata extra_info::metadata::kGyroDelayTime，也就是INSExtraMetadata.gyroTimestampAdjust。一般不需要我们配置，Stabilizer会从Asset读取，如果需要配置也可以修改。
- (void)setDelayTimeMs:(float)delayTimeMs;
- (float)delayTimeMs;

/// can only set use main orientation before load data.
- (void)setUseMainOrientationWhileStabOff:(BOOL)useMainOrientationWhileStabOff;
- (BOOL)useMainOrientationWhileStabOff;

///@brief: optimise bullet-time effect,sometimes rotation plane isn't parallel to the ground,  sometimes we get unnatural effects in different aspects(such as 4:3). ** set before loadData**
///@note: in radian, range from [-pi/2, pi/2]
- (void)setBulletTimePitch:(double)pitch;
- (double)bulletTimePitch;

/**
 * 是否禁用第二路曝光数据，如果第二路曝光数据非法，需要将disableSecondaryExposure设置为true
 */
- (void)setDisableSecondaryExposure:(BOOL)disableSecondaryExposure;
- (BOOL)disableSecondaryExposure;

/**
 * 相对水平阈值设置，注意事项：
 * 1、仅在 stabtype 为 INS_RELATIVE_HORIZON_LINE_REFINE 情况下进行设置
 * 2、普通小角度水平线校正档位应该配置 10°，45° 水平线校正配置 38°, 常规取值范围 [ 0, 38° ]
 */
- (void)setRelativeHorizonThreshold:(double)relativeHorizonThreshold;
- (double) getRelativeHorizonThreshold;

/// 是否是从缓存加载
-(BOOL)isLoadedFromCache;

/// 不是必须调用，内部会有默认的timemap数据，如果你想修改Stabilizer内部使用的timemap data，则通过这个接口（如主副码流切换的场景）
- (void)setTimeMapperDataWithAsset:(INSVideoAsset *)videoAsset;

@end


@interface INSSequenceStabilizer (Tool)

+ (BOOL)supportAutoFov:(INSStabilizerStabMode)mode;

/// @brief get camera horizatal fov at  idxTime. 动态fov， x-fov，角度
/// @param idxSegmentTime 兼容循环录影定义的通用的时间戳格式，可以从INSSampleGroup. meta.segmentIdxTime
/// @return horizatal fov in radians
/// @warning make sure offline filter type INSStabilizerFootageFilterType is AutoFov
- (double)getAutoHorizonFovDegree:(INSIdxTimed *)idxSegmentTime;

/// @brief get camera horizatal fov at  idxTime. 动态fov， x-fov，角度
/// @param segmentIndex 普通视频这里为0；循环录影文件则根据当前帧属于哪个子片段赋值，可以从INSSampleGroup. meta.segmentIndex
/// @param segmentSrcTime 可以从INSSampleGroup. meta.segmentSrcTime获取
/// @return horizatal fov in radians
/// @warning make sure offline filter type INSStabilizerFootageFilterType is AutoFov
- (double)getAutoHorizonFovDegree:(int)segmentIndex segmentSrcTime:(double)segmentSrcTime;

/// 获取当前时间下的相机状态
- (float)calcCameraRollWithOffset:(float) frameTimeMs;


- (nullable NSArray<INSMediaGyroRoll *> *)calcMediaGyroRollAngleWithTimelist:(NSArray<INSIdxTimed *> *)timeList;

/// 在当前的对象下生产一个trim后的新对象，不影响当前Stabilizer的使用
- (nullable INSSequenceStabilizer *)trim:(INSIdxTimed *)startIdxTime end:(INSIdxTimed *) endIdxTime;

@end

@interface INSSingleStabilizer : INSStabilizer

@property (nonatomic, readonly) INSStabilizerParam *param;

@property (nonatomic, readonly) INSAsset * asset;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithAsset:(INSAsset *)asset param:(INSStabilizerParam *)param;

- (nullable NSError *)loadData;

- (nullable NSError *)loadData:(nullable void (^) (NSUInteger loadedSize, NSUInteger totalSize))progressHandler;

- (GLKQuaternion)getStabilizerQuaternion:(double)timestampMs;

- (GLKQuaternion)getDirectionalQuaternion:(double)timestampMs;

- (GLKQuaternion)getStabilizerMat:(double)timestampMs;

- (GLKQuaternion)getDirectionalMat:(double)timestampMs;

- (void)setStabType:(INSStabilizerStabMode)stabType;

- (INSStabilizerStabMode)getStabType;

- (bool)isDataDirty:(int)stateId currentStateId:(int *)currentStateId;

- (double)getReallyGyroTimestampInMs:(INSIdxTimed *)idxTime index:(int) index;
@end

NS_ASSUME_NONNULL_END
