//
//  INSStabalizerPrecomputer.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/12/6.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSAsset;
@class INSStabilizerParam;
@class INSStabilizerDynamicParam;

typedef NS_ENUM(NSInteger, INSStabalizerPreCalculatorSaveErrorCode) {
    /// same cache already exist
    INSStabalizerPreCalculatorSaveErrorCodeAlreadyExist = -30001,
    
    ///timestamp and gyro data size don't match
    INSStabalizerPreCalculatorSaveErrorCodeBuildDataFailed = -30002,
    
    /// write to file failed, check path.
    INSStabalizerPreCalculatorSaveErrorCodeWriteFailed = -30003,
    
    /// not call calculate
    INSStabalizerPreCalculatorSaveErrorCodeNotPrepared = -30004,
};


@class INSMediaGyroRoll;
@interface INSStabilizerPreCalculator : NSObject


@property (nonatomic, readonly) INSAsset * asset;

/// 初始化的入参，如缓存、是否从流式加载、防抖模式，通过属性配置
@property (nonatomic, readonly) INSStabilizerParam *param;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithAsset:(INSAsset *)asset param:(INSStabilizerParam *)param;

/// 同步接口，功能和行为与带回调的版本相同，只是没有回调信息抛出，建议用带回调的接口
- (nullable NSError *)calculate;

/// 同步接口，如果readInStreamMode下，则每次成功加载streamBatchCount大小的陀螺仪数据是，都会抛出一次progressHandler. 如果非readInStreamMode，则无论脱落数据多大，都会只的加载完毕后，调用一次
- (nullable NSError *)calculate:(nullable void (^) (NSUInteger loadedSize, NSUInteger totalSize))progressHandler;

/// 同步接口，流式加载+流式写入防抖数据，仅超大文件使用，因为流式防抖效果不太好
- (nullable NSError *)streamCalculateAndSave:(NSString *)path;

/// 停止calculate； 对于很长的陀螺仪加载会很久，如果用户退出相应的页面，调用cancelCalculate是一个好的决定
- (void)cancelCalculate;

/// 将当前运算结果存储到指定路径，当你调用check通过后，都可以无需再次调用init-calculate这套耗时的操作
/// @param path like '/var/mobile/Containers/Data/Application/F4E853E4-D873-4EEB-B6FF-F86A9776C65E/', without scheme file://
- (nullable NSError *)save:(NSString *)path;


- (BOOL)IsValid;

/// 校验执行文件是否是可用的缓存文件
+ (BOOL)checkCache:(NSString *)path;

@end

/// **NOTE**: All you set here should before **calculate**, and will save to disk when you call save
@interface INSStabilizerPreCalculator (Configuration)

/// 设置子弹时间的沿着中轴旋转时的俯仰角 before calling **calculate**
- (void)setBulletTimePitch:(double)pitch;

/// 如果有副码流，可以设置下来，方便把副码流的timeMapper数据也缓存下来。后续用于在INSRuntimeStabilizer中实现主副码流切换的场景
- (void)setTimeMapperDataWithVideoAssetLRV:(INSVideoAsset *)videoAssetLRV;

/// 是否是从缓存加载
- (BOOL)isLoadedFromCache;
- (double)getBulletTimePitch;

@end

@interface INSStabilizerPreCalculator (Tool)
/// 暂时使用该接口获取
- (nullable NSArray<INSMediaGyroRoll *> *)calcMediaGyroRollAngleWithTimelist:(NSArray<INSIdxTimed *> *)timeList;

@end


NS_ASSUME_NONNULL_END
