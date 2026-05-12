//
//  INSRoadFlowPersonSegmentor.h
//  INSCoreMedia
//
//  Created by HFY on 2022/6/2.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@class INSPlayerImage;
@class INSScreenRecorder;

@interface INSRoadFlowPersonSegmentorConfiguration : NSObject
@property (nonatomic, copy) NSString *cacheImageDir;
@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* roadModelIDPathList;    //保存模型ID和路径的数组，马路延时的
@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* detectModelIDPathList;    //保存模型ID和路径的数组,追踪的
@end

@interface INSRoadFlowPersonSegmentor : NSObject
- (instancetype)init NS_UNAVAILABLE;
- (instancetype) initWithConfiguration:(INSRoadFlowPersonSegmentorConfiguration *)config;
- (nullable NSError *) prepare;  // 初始化，有可能失败
- (bool) checkHasCache; // 检查是否已有缓存
- (nullable NSError *) feedFrame:(INSPlayerImage *)playerImage;
- (nullable NSError *) finish;
@end


NS_ASSUME_NONNULL_END
