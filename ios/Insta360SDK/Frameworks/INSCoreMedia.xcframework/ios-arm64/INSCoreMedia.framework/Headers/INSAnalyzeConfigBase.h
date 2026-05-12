//
//  INSAnalyzeConfigBase.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSStabilizer.h"
#import "INSRenderModelType.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAnalyzeAlgoType) {
    INSAnalyzeAlgoTypeNone,             // 对齐FCP增设索引为0的type
    INSAnalyzeAlgoTypeAutoEditorV3,     // 摘要3.0
    INSAnalyzeAlgoTypeForward,          // 前进方向分析
    INSAnalyzeAlgoTypeHeroFollow,       //主角视角分析
    INSAnalyzeAlgoTypeApeiBestView,  // APEI封面图
    INSAnalyzeAlgoTypeApeiFrontend,       //APEI前端分析
    INSAnalyzeAlgoTypeApeiBackEnd,      // APEI后端分析
    INSAnalyzeAlgoTypeHeroFollowV2,     // 主角视角 v2
    INSAnalyzeAlgoTypeApeiCycling,     //  骑行场景分析
    INSAnalyzeAlgoTypePanoEditFront,    //  高光结构化前端算法
    INSAnalyzeAlgoTypePanoEditFilter,    //  高光Filter算法
    INSAnalyzeAlgoTypeAutoEditorV35,     // 平面剪辑3.5
    INSAnalyzeAlgoTypeHybridEdit,       //一键成片混剪
    INSAnalyzeAlgoTypeHybridEditUpdateMusic, //一键成片混剪更新音乐
};


@interface INSAnalyzeDebugInfo : NSObject
@property (nonatomic) BOOL enableLog;                                //调试日志，默认值NO

@property (nonatomic) BOOL enableCache;                              //将中间过程（图像、等）保存到cache,  默认值NO
@property (nonatomic, copy) NSString *cachePath;

@property (nonatomic) BOOL enableLoadCacheImage;                     //从cache中加载图像进行分析,  默认值NO
@property (nonatomic, copy) NSString *loadCacheImagePath;
@end


@interface INSAnalyzePerformanceInfo : NSObject

@end


@interface INSAnalyzeRenderInfo : NSObject
@property (nonatomic) int renderWith;
@property (nonatomic) int renderHeight;
@property (nonatomic, strong) INSRenderModelType *renderModelType;
@property (nonatomic, strong, nullable) INSStabilizer *stabilizer;
@property (nonatomic, copy, nullable) NSString* offset;
@end


@interface INSExtractFrameInfo : NSObject
@property (nonatomic) int videoTrackCount;
@property (nonatomic) bool reverseVideoTrackOrder;
@property (nonatomic) bool isLrv;
@end



@interface INSAnalyzeConfigBase : NSObject

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithAnalyzeAlgoType:(INSAnalyzeAlgoType)type;

@property (nonatomic, readonly) INSAnalyzeAlgoType type;
@property (nonatomic, strong, nullable) INSAnalyzeDebugInfo *debugInfo;
@property (nonatomic, strong) INSAnalyzePerformanceInfo *performanceInfo;
@property (nonatomic, strong) INSExtractFrameInfo *extractframeInfo;
@end






NS_ASSUME_NONNULL_END
