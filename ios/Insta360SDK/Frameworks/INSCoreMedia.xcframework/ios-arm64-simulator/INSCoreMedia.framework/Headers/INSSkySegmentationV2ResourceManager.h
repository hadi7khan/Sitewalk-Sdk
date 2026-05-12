//
//  INSSkySegmentationV2ResourceManager.h
//  INSCoreMedia
//
//  Created by HFY on 2022/8/16.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@class INSPlayerImage;
@class INSSphericalFlatOffscreenRender;

typedef INSPlayerImage *_Nullable(^BackgroundImageFetecherBlk)(double fg_pts_ms);

@interface INSSkySegmentationV2ResourceManagerConfiguration : NSObject
/// 前景视频帧率，用于估算视频帧的序号
@property (nonatomic) double fps;
/// 特效在成片时间轴上的开始时间，毫秒，默认0ms
@property (nonatomic) double startTime;
/// 缓存路径，存放特定前景的预处理结果（缩略图和分割mask），【无论预处理还是预览导出都必须配置】，不同的前景视频不能共享
/// 预处理向其写数据，渲染（预览和导出）从中读数据
/// 由调用者维护这个文件夹的创建、销毁；如果文件夹不存在会报错
@property (nonatomic, copy) NSString *cacheImageDir;
@property (nonatomic, copy) NSString *foregroundBinaryPath;   // 陀螺仪数据路径
/// 获取背景图片的回调，必须给定
/// 若后景原片为全景，希望显示
@property (nonatomic, strong, nullable) INSSphericalFlatOffscreenRender *backgroundRender;
@property (nonatomic, strong, nonnull) BackgroundImageFetecherBlk backgroundImageFetecherCallback;

@end

@protocol INSUpdatePlayerImageProtocol;
@interface INSSkySegmentationV2ResourceManager : NSObject<INSUpdatePlayerImageProtocol>

- (instancetype)init NS_UNAVAILABLE;
- (instancetype) initWithConfiguration:(INSSkySegmentationV2ResourceManagerConfiguration *)config;
- (nullable NSError *) prepare;  // 初始化，有可能失败
// 天空不透明度，取值[0, 1]， 取0时完全为前景（用户拍摄素材）天空，取1时完全为后景（服务器分发特效视频）天空
@property (nonatomic) double skyAlpha;
// 环境色，取值[0, 1]， 取0时成片前景部分保持原始色调，取1时前景部分色调调整到与后景色调一致
@property (nonatomic) double colorAdjust;

@end
NS_ASSUME_NONNULL_END
