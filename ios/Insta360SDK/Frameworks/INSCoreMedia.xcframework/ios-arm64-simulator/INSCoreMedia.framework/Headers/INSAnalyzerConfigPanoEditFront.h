//
//  INSAnalyzerConfigPanoEditFront.h
//  INSCoreMedia
//
//  Created by kangzai on 2025/03/22.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSVideoAsset.h"
#import "INSAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSSceneModelMap.h"
#import "INSAnalyzeConfigBase.h"
#import "INSProposalsBuffer.h"
NS_ASSUME_NONNULL_BEGIN

@class INSExtraGyroData;

@interface INSAnalyzerConfigPanoEditFrontConfig : NSObject

@property (nonatomic, copy) NSString *rootDir;

@property (nonatomic, strong) NSArray<NSString*>* urls;

@property (nonatomic, assign) int64_t start;

@property (nonatomic, assign) int64_t end;

@property (nonatomic) BOOL isCloud; // 是否是云素材 1M副码流

// 主码流或1M流宽高（实际要渲染应用的size）
// 同AutoPanoCutTotalAnalyze.Config里的width和height
@property (nonatomic, assign) int width;

@property (nonatomic, assign) int height;

@property (nonatomic, nonnull, strong) INSAsset *asset;

@property (nonatomic, strong) INSStabilizer *stabilizer;

@property (nonatomic, copy) NSString *stabilizerPath;

@property (nonatomic) BOOL isParallel;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* editorModelIDPathList;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* apeiModelIDPathList;

@property(nonatomic, nullable) INSProposalsBuffer *forwardProposalBuffer;

@property(nonatomic, nullable) INSProposalsBuffer *editorProposalBuffer;

@property(nonatomic, nullable, strong) NSData *apeiBuffer;

@property (nonatomic) BOOL useApei;

@property (nonatomic) BOOL isDebug;

@property (nonatomic) BOOL writeImage;

@property (nonatomic, nonnull, copy) NSString *triggerSource;

@end




@interface INSAnalyzerConfigPanoEditFront: INSAnalyzeConfigBase

- (instancetype)init;

- (void)setConfig:(INSAnalyzerConfigPanoEditFrontConfig *)config;  //使用INSAnalyzerConfigPanoAEFrontInfo

@end


NS_ASSUME_NONNULL_END
