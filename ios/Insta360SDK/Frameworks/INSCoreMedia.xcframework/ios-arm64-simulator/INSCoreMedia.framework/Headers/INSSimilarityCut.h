//
//  INSSimilarityCut.h
//  INSCoreMedia
//
//  Created by Jormungand on 2023/3/20.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSOutputVideo.h"
#import "INSCacheData.h"
#import "INSGyroPBPlayer.h"
#import "INSSceneModelMap.h"

@class INSDefringeInfo;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger,INSSimilarityCutErrorCode){
    INSSimilarityCutSuccess = 0,
    INSSimilarityCutParserError = -101,
};

#pragma mark - INSFeedFrameConfig

@interface INSFeedFrameConfig : NSObject

@property(nonatomic) NSURL* url;
/// 平台组读文件尾也可以得到，但是app也需要根据该状态确定要不要给yFov_rad、distance、gyroPlayer赋值，因此app来读
@property(nonatomic) BOOL is_flow_state_online;
@property(nonatomic, copy) NSString* offset;
@property(nonatomic) float xFov;
@property(nonatomic) float distance;
// 平台组读文件尾也可以得到，但是app有时候会对防抖数据做优化，因此app传给平台组
@property(nonatomic) INSGyroPBPlayer* gyroPlayer;

// 下面这三个值无论 is_flow_state_online 为 true 还是 false 都需要填写
@property(nonatomic) double fps;
@property(nonatomic) int width;
@property(nonatomic) int height;

/* debug */
@property(nonatomic) BOOL debug; // 为 true 打开 debug 模式，会缓存被喂给算法的cv mat
@property(nonatomic, nullable, copy) NSString* cache_dir; // cv mat图片的保存路径

/// 开启去紫边
@property (nonatomic, strong, nullable) INSDefringeInfo *defringeInfo;

@end

#pragma mark - INSSimilarityCutProtocol

@protocol INSSimilarityCutProtocol <NSObject>
- (void) onProgress:(double) progress;
- (void) onResultWithError:(nullable NSError*) error CacheData:(nullable INSCacheData*) cache_data;
@end

#pragma mark - INSSimilarityCut

@interface INSSimilarityCut : NSObject

@property(nonatomic, strong) NSMutableArray<INSOutputVideo*>* outputVideos; // 裁取信息数组
@property(nonatomic, strong) NSMutableArray<NSURL*>* errorUrls; // 错误片段数组

/// @brief init model
- (nullable instancetype) initWithModelInfo:(NSArray<INSModelIDPath*>*) modelIDPathList;    // 参数为保存模型ID和路径的数组

/// @note 不支持副码流
/// @brief Each video material needs to call this function
/// @param delegate - Progress and detailed error information callback function
- (void) feedFrameFromConfig:(INSFeedFrameConfig*) config Delegate:(id<INSSimilarityCutProtocol>) delegate;

/// 设置缓存，重新开始时，如果素材有缓存，则传入 url 对应的 CacheData，素材没有缓存则进行 FeedFrame
/// @param cache_data - FeedFrame 时通过 INSSimilarityCutProtocol 得到
/// @return 0 - success | 12 - fail
- (NSError*_Nullable) addCut2Buffer:(INSCacheData*) cache_data;

/// @brief Call this function after all video materials are processed, and Make outputVideos and errorUrls Valid
- (NSError*_Nullable) detect;

/// @brief 取消操作。
- (void) cancel;

/// @note 应该在每个阶段结束时使用，如果想在素材处理进行时释放资源，应该先调用 cancel 取消处理，再调用 close。
/// @brief 主动释放资源。假设共有5个素材，第3个素材处理完时调用close释放资源，那么重新开始时从init开始。
- (void) close;

@end

NS_ASSUME_NONNULL_END
