//
//  INSAutoPanoCutFront.h
//  INSCoreMedia
//
//  Created by dml on 2024/1/15.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSAutoPanoCutFront_h
#define INSAutoPanoCutFront_h

#import <Foundation/Foundation.h>

#import "INSVideoAsset.h"
#import "INSRuntimeStabilizer.h"
#import "INSProposalsBuffer.h"
#import "INSSceneModelMap.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSImageLayout);

@interface INSAutoPanoCutFrontInfo : NSObject

@property (nonatomic, strong) NSMutableArray<NSString*>* urls;  //抽帧路径

@property (nonatomic) INSAsset *asset;
@property (nonatomic, strong) INSStabilizer *stabilizer;
@property (nonatomic, strong) NSArray<INSModelIDPath*>* models;

@property (nonatomic) INSImageLayout imageLayoutType;
@property (nonatomic) INSImageLayout secondLayoutType;
@property (nonatomic) BOOL secondStreamEnabcle;  // 副码流置为 true
@property (nonatomic, copy) NSString * offset;  // 拼接offset，与App预览保持一致（壳识别算法等）
@property (nonatomic) int queueCapacity;                          // 默认 5， 并行队列大小
@property (nonatomic) BOOL isDebug;                               // debug 模式打开log
@property (nonatomic) BOOL wirteImage;                            // 是否存储分析图片
@property (nonatomic, strong) NSString * debugPath;               // 路径不带最后一个反斜杠 '/'
@property (nonatomic) void(^autoPanoCutRateCallBack)(float rate); // 进度回调
@property (nonatomic) BOOL openMnn;
@property (nonatomic) BOOL isPano;  // 是否是2:1全景图
@property (nonatomic) int panoWidth;        // 2:1全景图宽度
@property (nonatomic) int panoHeight;       // 2:1全景图高度

@end


@interface INSAutoPanoCutFront : NSObject


-(nullable NSError*)loadInfo:(INSAutoPanoCutFrontInfo*)info;

-(nullable INSProposalsBuffer*)getResultWithError:(NSError**)error;

-(void)cancel;

//+(void)preLoad;
+(nullable NSError*)preLoad:(NSArray<INSModelIDPath*>*)modePaths;
@end

NS_ASSUME_NONNULL_END

#endif /* INSAutoPanoCutFront_h */
