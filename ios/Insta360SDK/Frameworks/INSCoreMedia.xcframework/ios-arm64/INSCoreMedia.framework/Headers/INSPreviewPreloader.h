//
//  INSPreviewPreloader.h
//  INSCoreMedia
//
//  Created by zhou on 2024/5/15.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSPreviewPreloader_h
#define INSPreviewPreloader_h

#import <Foundation/Foundation.h>

@class INSPreviewPreloader;
@class INSPwPreloaderSetting;
@class INSPwPreloadEntry;
@class INSPwPreloadNotifyEntry;

NS_ASSUME_NONNULL_BEGIN

#pragma mark- ======= Protocol Define ======
#pragma mark Protocol=======INSPreviewPreloaderDeleagte
/// 用于通知preload结果的协议
@protocol INSPreviewPreloaderDeleagte <NSObject>
@required
/**
 * @brief 回调通知preload结果, 会在主线程中回调
 * @param notifyEntry see INSPwPreloadNotifyEntry
 */
- (void)preloadNotify:(INSPwPreloadNotifyEntry *)notifyEntry;
@end

#pragma mark- ======= Class Define ======
#pragma mark Class=======INSPreviewPreloader
/// INSPreviewPreloader 云播放预加载器
@interface INSPreviewPreloader : NSObject
///< 用于通知preload结果的协议, @see INSPreviewPreloaderDeleagte
@property (nonatomic, weak) id<INSPreviewPreloaderDeleagte> delegate;

/**
 * @brief INSPreviewPreloader
 * @param setting see INSPwPreloaderSetting
 */
- (instancetype)initWithPreloaderSetting:(INSPwPreloaderSetting *)setting;

/**
 * @brief 异步preload一个资源
 * @param entry see INSPwPreloadEntry
 */
- (void)preloadAsync:(INSPwPreloadEntry *)entry;

/**
 * @brief 中断当前的所有操作
 */
- (void)interrupt;
@end

#pragma mark Class=======INSPwPreloaderSetting
/// PwPreload的设定
@interface INSPwPreloaderSetting : NSObject
///< cache目录，需要和 @ref Previewer3::SetCacheDirectory 一致
@property (nonatomic, copy) NSString *cacheDir;
///< 设置内部的线程数, 默认值是1
@property (nonatomic, assign) int threadNum;
///< 下载限速 bytes per second, 默认值是0
@property (nonatomic, assign) int64_t networkRate;
///< 下载限速，指定buffer大小。默认值是0 单位是bytes。需要同时设定ioBufferSize和networkRate，限速才会生效
@property (nonatomic, assign) int64_t ioBufferSize;
@end

#pragma mark Class=======INSPwPreloadEntry
/// INSPwPreloadEntry 指定某个资源加载的参数
@interface INSPwPreloadEntry : NSObject
///< 你可以用这个id来标识某个task。默认值是0
@property (nonatomic, assign) int uniqueId;
///< mp4 or dash url
@property (nonatomic, copy) NSString *url;
///< 指定cache起始的时间, 单位ms. 默认值是0.0
@property (nonatomic, assign) double cacheStartTimeMs;
///< 指定cache的时长，单位ms. 默认值是0.0
@property (nonatomic, assign) double cacheDurationMs;
///< 指定要对哪条流做cache, 默认-1，由bmg来决定(默认加载高清的流)，dash only
@property (nonatomic, assign) int videoStream;
///< 指定要cache的音频流，默认-1， 表示所有的音频流都做cache. dash only.
@property (nonatomic, assign) int audioStream;
@end

#pragma mark Class=======INSPwPreloadNotifyEntry
/// 用于存储通知数据，传递更上层
@interface INSPwPreloadNotifyEntry : NSObject
///< preload entry, 可以通过获取uniqueId来知道对应哪个preload task
@property (nonatomic, strong) INSPwPreloadEntry *entry;
///< error code, 0表示cache完成，否则表示出错。(错误也许可以忽略，上层自己决定)
@property (nonatomic, assign) int error;
///< 具体报错信息
@property (nonatomic, copy) NSString *errorStr;
@end

NS_ASSUME_NONNULL_END

#endif /* INSPreviewPreloader_h */
