//
//  INSAutoPanoCutFront.h
//  INSCoreMedia
//
//  Created by dml on 2024/1/15.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSAutoForwardDirect_h
#define INSAutoForwardDirect_h

#import <Foundation/Foundation.h>

#import "INSVideoAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSProposalsBuffer.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAutoForwardDirectInfo : NSObject

@property (nonatomic) NSMutableArray<NSString*>* urls;  //抽帧路径

@property (nonatomic) INSAsset *asset;
@property (nonatomic) INSStabilizer *stabilizer;

@property (nonatomic) int queueCapacity;

@property (nonatomic) BOOL isDebug;         // debug 模式打开log
@property (nonatomic) BOOL wirteImage;      // 是否存储分析图片
@property (nonatomic, copy) NSString * debugPath; // 路径不带最后一个反斜杠 '/'

@property (nonatomic) void(^autoPanoCutRateCallBack)(float rate); // 进度回调
@property (nonatomic) BOOL isPano;      // 视频是否是2:1全景
@property (nonatomic) int panoWidth;        // 2:1全景图宽度
@property (nonatomic) int panoHeight;       // 2:1全景图高度

@end


@interface INSAutoForwardDirect : NSObject


-(nullable NSError*)loadInfo:(INSAutoForwardDirectInfo*)info;


-(nullable INSProposalsBuffer*)getResultWithError:(NSError**)error;


-(void)cancel;

@end
#endif /* INSAutoPanoCutFront_h */

NS_ASSUME_NONNULL_END
