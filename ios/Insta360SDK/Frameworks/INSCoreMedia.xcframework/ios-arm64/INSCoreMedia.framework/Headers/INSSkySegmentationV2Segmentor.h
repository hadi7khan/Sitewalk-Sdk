//
//  INSSkySegmentationV2Segmentor.h
//  INSCoreMedia
//
//  Created by HFY on 2022/8/16.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN
@class INSSampleGroup;
@interface INSSkySegmentationV2SegmentorConfiguration : NSObject
/// 缓存路径，存放特定前景的预处理结果（缩略图和分割mask）
/// 由调用者维护这个文件夹的创建、销毁；如果文件夹不存在会报错
@property (nonatomic, copy) NSString *cacheImageDir;
/// 暂时只处理任意比例的平面图片，该属性不生效
@property (nonatomic) bool is2to1Panorama;

@property (nonatomic, copy) NSString *skySegmentModelPath;
@end

@interface INSSkySegmentationV2Segmentor : NSObject
- (instancetype)init NS_UNAVAILABLE;
- (instancetype) initWithConfiguration:(INSSkySegmentationV2SegmentorConfiguration *)config;
- (nullable NSError *) prepare;  // 初始化，有可能失败
- (bool) checkHasCache; // 检查是否已有缓存
- (nullable NSError *) feedFrame:(INSSampleGroup *)sampleGroup;
- (nullable NSError *) finish;
@end

NS_ASSUME_NONNULL_END
