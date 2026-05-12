//
//  INSAutoPanoCutFront.h
//  INSCoreMedia
//
//  Created by dml on 2024/1/15.
//  Copyright © 2024 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>

//#import "INSVideoAsset.h"
//#import "INSRuntimeStabilizer.h"
//#import "INSProposalsBuffer.h"

#import "INSAutoPanoCutFront.h"
#import "INSAutoForwardDirect.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSImageLayout);


typedef NS_ENUM(NSInteger, INSAutoPanoCutTotalFrontAnalyzeType) {
    INSAutoPanoCutTotalFrontAnalyzeTypeAll,  // 同时分析两个步骤
    INSAutoPanoCutTotalFrontAnalyzeTypeEditor, // 剪辑数据
    INSAutoPanoCutTotalFrontAnalyzeTypeForward, // 前进方向
};



@interface INSAutoPanoCutTotalFrontAnalyzeInfo : NSObject

@property (nonatomic) INSAutoPanoCutTotalFrontAnalyzeType analyzeType; // 选择分析类型
@property (nonatomic) BOOL isParallel; // 默认并行， 为true

@property (nonatomic, strong) NSMutableArray<NSString*>* urls;  //抽帧路径

@property (nonatomic, strong) INSAsset *asset;
@property (nonatomic, strong) INSStabilizer *stabilizer;
@property (nonatomic, copy) NSString * stabilizerPath;
@property (nonatomic, copy) NSString * offset;  // 拼接offset，与App预览保持一致（壳识别算法等）
@property (nonatomic) int width;
@property (nonatomic) int height;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* models;

@property (nonatomic) INSImageLayout imageLayoutType;
@property (nonatomic) INSImageLayout secondLayoutType;
@property (nonatomic) BOOL secondStreamEnabcle;  // 副码流置为 true

@property (nonatomic) int editorQueueCapacity;       // 默认 5， 并行队列大小
@property (nonatomic) int forwardQueueCapacity;      // 默认 5， 并行队列大小

@property (nonatomic) BOOL isDebug;          // debug 模式打开log
@property (nonatomic) BOOL wirteImage;       // 是否存储分析图片
@property (nonatomic, copy) NSString * debugPath;  // 路径不带最后一个反斜杠 '/'

@property (nonatomic) void(^totalRateCallBack)(float rate);  // 进度回调

@property (nonatomic) BOOL openEditorMnn;

@property (nonatomic) BOOL isPano;          // 输入的视频是否是2:1全景图
@property (nonatomic) int panoWidth;        // 2:1全景图宽度
@property (nonatomic) int panoHeight;       // 2:1全景图高度

@property (nonatomic) BOOL isTrim;
@property (nonatomic) float trimStartTime;
@property (nonatomic) float trimEndTime;

@end


@interface INSAutoPanoCutTotalFrontAnalyze : NSObject


-(nullable NSError*)loadInfo:(INSAutoPanoCutTotalFrontAnalyzeInfo*)info;

-(nullable NSError*)analyze;

-(nullable INSProposalsBuffer*)getEditorResult:(NSError**)error;

-(nullable INSProposalsBuffer*)getForwardResult:(NSError**)error;


/// 异步取消，调用后立即返回
-(void)cancel;

/// 同步取消，等待analyze函数运行完成后才会返回
-(void)cancelSync;

-(void)releaseHandle;

// 旧代码
//-(nullable NSError*)loadInfoTest:(INSAutoPanoCutTotalFrontAnalyzeInfo*)info;
//-(nullable NSError*)analyzeTest;

@end

NS_ASSUME_NONNULL_END

