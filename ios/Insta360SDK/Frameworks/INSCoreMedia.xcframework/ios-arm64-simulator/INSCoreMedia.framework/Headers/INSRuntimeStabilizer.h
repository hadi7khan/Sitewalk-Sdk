//
//  INSRuntimeStabilizer.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/12/1.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSStabilizer.h"
#import "INSGyroPBPlayer+Tools.h"
#import "INSStabCloudCache.h"

NS_ASSUME_NONNULL_BEGIN

@class INSRuntimeStabBuilder;
@class INSMediaGyroRoll;

typedef NS_ENUM(NSInteger, INSLookUpCameraDirection);

typedef NS_ENUM(NSInteger, INSRuntimeStabilizerErrorCode) {
    INSRuntimeStabilizerErrorCodeNoBuilder = -10001,
    INSRuntimeStabilizerErrorCodeBuilderPathNil = -10002,
    INSRuntimeStabilizerErrorCodeCacheCacheFailed = -10003,
    INSRuntimeStabilizerErrorCodeCacheNotExistOrExpired = -10004,
};

typedef NS_ENUM(NSInteger, INSRuntimeStabilizerDirect) {
    INSRuntimeStabilizerDirectOpen,
    INSRuntimeStabilizerDirectOther,
};


@interface INSRuntimeStabilizer : INSStabilizer

@property (nonatomic, readonly) INSRuntimeStabBuilder *builder;

@property (nonatomic, readonly) long long memorySize;

@property (nonatomic, readonly) bool deleteQuat;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithBuilder:(INSRuntimeStabBuilder *)builder;

/// 耗时操作，内部会执行I\O
/// @return NSError  if nil means success, other is fail, error code see INSRuntimeStabilizerErrorCode. 失败时可以重新生成缓存
/// 但是你要确认不是其他错误导致error，防止占用资源
- (nullable NSError *)build;

+ (nullable INSRuntimeStabilizer *)loadStabCloudCache:(INSStabCloudCache *)cloudCache;

@end

/// 随时修改内部获取矩阵的状态，每个方法的作用见注释即可，一般不耗时。**用于build之后调用 **
@interface INSRuntimeStabilizer (Configuration)

/// 如果配置防抖模式、配置autofov，以及单鱼眼、广角模式使用的fov、distance等参数，以及精准时间戳， 都通过这个接口，这个接口一旦被调用，都会调用内部commit操作，这是一个耗时操作，尽量减小调用次数一次配置齐全。
/// 每次配置，需要把dynamicParam配置齐全，如：只有fov进行了改动，也需要对offset赋值
- (BOOL)setDynamicValuesWithDynamicParam:(INSStabilizerDynamicParam *)dynamicParam;

/// 一些状态如防抖模式通过这个参数查看，随着初始化，这个属性会被创建出来，并且将在INSStabilizerParam中出现的属性、但后期支持动态修改的属性定义该变量中，且给予初始值。
- (INSStabilizerDynamicParam *)dynamicParam;

/// extra metadata extra_info::metadata::kGyroDelayTime，也就是INSExtraMetadata.gyroTimestampAdjust。一般不需要我们配置，Stabilizer会从Asset读取，如果需要配置也可以修改。
- (void)setDelayTimeMs:(float)delayTimeMs;
- (float)delayTimeMs;

/// can only set use main orientation before load data.
- (void)setUseMainOrientationWhileStabOff:(BOOL)useMainOrientationWhileStabOff;
- (BOOL)useMainOrientationWhileStabOff;

/// 如果你在INSStabilizerPreCalculator中，配置了setTimeMapperDataWithVideoAssetLRV，那么可以用于副码流、主码流jumpcut文件的切换播放
- (void)setUseLRVTimemapData:(BOOL)useLRVTimemapData;

/// 是否开启减少迭代的加速方案，减少卡顿，但是防抖效果会差一点
- (void)SetSpeedUpFlag:(BOOL)speedUpFlag;

/// 适用于广角视频，想使用panini的场景, 需要传入INSStabilizerProjectTypePanini，防止画面出界
/// 默认值为INSStabilizerProjectTypeStereoScopic，全景视频可以传入这个值，或者不传.
/// 支持单独更新，内部会进行commit
- (BOOL)setProjectionType:(INSStabilizerProjectType)stabProjectionType;

/**
* @brief Set boundary redundancy rate to avoid black border. Default value is 0.01
* 用于配置防抖空间冗余区域
* @param rate 冗余区域的比例，比例越小，用于防抖的画面越大, 常规取值范围[0,0.02]
*/
- (void)SetBoundaryRedundancyRate:(double)rate;
- (double)GetBoundaryRedundancyRate;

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

/// 从防抖对象中获取
- (INSStabilizerProjectType)getProjectionType;

@end

@interface INSRuntimeStabilizer (Tool)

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
- (float)calcCameraRollWithOffset:(float)frameTimeMs;

/// 只能支持INSRuntimeStabBuilder内的时长是有效的，如果超过范围，则会取边界点的值
- (nullable NSArray<INSMediaGyroRoll *> *)calcMediaGyroRollAngleWithTimelist:(NSArray<INSIdxTimed *> *)timeList;

- (INSRuntimeStabilizerDirect)getDirection;

- (double)calcLookUpDurationRateWithThresh:(double)thresh cameraDirection:(INSLookUpCameraDirection)cameraDirection;

@end

NS_ASSUME_NONNULL_END
