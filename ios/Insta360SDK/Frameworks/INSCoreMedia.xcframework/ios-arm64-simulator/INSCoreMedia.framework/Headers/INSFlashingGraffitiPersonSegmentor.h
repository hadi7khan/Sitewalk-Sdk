//
//  INSFlashingGraffitiPersonSegmentor.h
//  INSCoreMedia
//
//  Created by HFY on 2022/8/16.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSFlashingGraffitiPersonSegmentorConfiguration : NSObject
@property (nonatomic, nullable) INSScreenRecorder *trackerRecorder;
@property (nonatomic, copy) NSString *cacheImageDir;
@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组
/// 光电涂鸦特效放大倍数，默认1.0倍不放大
@property (nonatomic) double scale;
@end

@interface INSFlashingGraffitiPersonSegmentor : NSObject
- (instancetype)init NS_UNAVAILABLE;
- (instancetype) initWithConfiguration:(INSFlashingGraffitiPersonSegmentorConfiguration *)config;
- (nullable NSError *) prepare;  // 初始化，有可能失败
- (bool) checkHasCache; // 检查是否已有缓存
- (nullable NSError *) feedFrame:(INSPlayerImage *)playerImage;
- (nullable NSError *) finish;
@end

NS_ASSUME_NONNULL_END
