//
//  BestViewAlgorithmWrapper.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2024/12/24.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef BestViewAlgorithmWrapper_h
#define BestViewAlgorithmWrapper_h

#import <CoreVideo/CVPixelBuffer.h>

#import "INSVideoAsset.h"

#import "INSSequenceStabilizer.h"
#import "INSDebugConfig.h"

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSBestViewResult : NSObject

// 输出的1:1平面图
@property (nonatomic, assign, nullable) CVPixelBufferRef coverImage;

// 视角评分
@property (nonatomic, assign) float score;

// 埋点json
@property (nonatomic, nonnull, copy) NSString *reportString;

@end

@interface INSBestViewConfig : NSObject

-(instancetype)initWithCVPixelBuffer:(CVPixelBufferRef)pixelBuffer;

// 输入的2:1全景图
@property (nonatomic, assign, nullable) CVPixelBufferRef panoImage;

@property (nonatomic, assign) float fps;

// 全景视频路径
@property (nonatomic, nonnull, strong) NSArray<NSString *> *urls;

// 全景视频对应的VideoAsset
@property (nonatomic, nonnull, strong) INSVideoAsset *asset;

// 全景视频对应的stabilizer
@property (nonatomic, strong) INSStabilizer *stabilizer;

// 机内数据Buffer
@property(nonatomic, nullable, strong) NSData *inCameraDataBuffer;

// 机内数据导出二进制数据所在路径
// 有机内数据的走前端分析结构将文件尾中APEI部分导出二进制文件，在此填写；
// 无机内数据的填“”。
@property (nonatomic, nonnull, copy) NSString *inCameraDataPath;

// 需要检测的视频帧序号
// 有机内数据的在机内数据中找对应帧的数据（如果找不到则找相邻的），从它们中获取得分最高帧作为封面；
// 无机内数据的从视频帧提取对应帧送入模型。
@property (nonatomic, strong ) NSArray<NSNumber *> *frameIndexes;

// 输出的封面图宽度
@property (nonatomic, assign) int coverWidth;

// 输出的封面图高度
@property (nonatomic, assign) int coverHeight;

// 调试开关：是否在debugPath目录下写入中间产物
@property (nonatomic, assign) bool isDebug;

// 图片调试开关：是否在中间产物内写入送入模型的图片、模型输出图片、封面图渲染图片
@property (nonatomic, assign) bool writeImage;

// 中间产物目录
@property (nonatomic, nonnull, copy) NSString *debugPath;

// 业务触发来源
@property (nonatomic, nonnull, copy) NSString *triggerSource;

@end

@interface INSBestViewAlgorithmWrapper : NSObject

@property (nonatomic, strong ) INSBestViewConfig *config;

- (instancetype)initWithConfig:(INSBestViewConfig *)config;

- (bool)run;
- (void)cancel;
- (INSBestViewResult * _Nullable)getResult;

@end

NS_ASSUME_NONNULL_END
#endif /* BestViewAlgorithmWrapper_h */
