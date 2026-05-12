//
//  INSAPeiFrontendAlgo.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/1/7.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSAPeiFrontendAlgo_h
#define INSAPeiFrontendAlgo_h

#import "INSVideoAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSDebugConfig.h"
#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
@interface INSFrontEndConfig : NSObject

//@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;
//@property (nonatomic, strong, nullable) INSStabilizer *stabilizer;
@property (nonatomic, copy, nullable) NSString *stabCachePath;
@property (nonatomic, copy, nullable) NSString *rootDir;
@property (nonatomic, nonnull, strong) NSArray<NSString *> *urls;
@property (nonatomic, nonnull, copy) NSString *modelPath;
@property (nonatomic, strong, nullable) INSDebugConfig *debugConfig;
@property (nonatomic, strong, nullable) INSAlgoRenderConfig *renderConfig;
@property (nonatomic, assign) bool parallel;//抽帧并行运行,默认false
@property (nonatomic, assign) bool saveResultJson;//保存中间结果json
@property (nonatomic, strong, nullable) NSArray<INSModelIDPath*> *modelIDPaths;//保存中间结果json

//@property (nonatomic, assign) double trimStartInMs; // 用作trim素材，经产品确认单个素材只trim一段
//@property (nonatomic, assign) double trimEndInMs; // 用作trim素材，经产品确认单个素材只trim一段

@property (nonatomic, nonnull, strong) NSArray<NSNumber*> *trimStartInMsArray;
@property (nonatomic, nonnull, strong) NSArray<NSNumber*> *trimEndInMsArray;
@property (nonatomic, copy, nullable) NSString *triggerSource;

/// 缩略图渲染的参数
@property (nonatomic, copy, nullable) NSString *thumbnailStitchOffset;
@property (nonatomic, assign) int thumbnailWidth;
@property (nonatomic, assign) int thumbnailHeight;
@property (nonatomic, assign) bool thumbnailColorAdjustEnable;//缩略图消色差,默认false

@end

//@interface INSApeiFrontendAlgo : NSObject
//
//typedef void (^ApeiFrontProgressCallback)(double progress);
//
//@property (nonatomic, strong ) INSFrontEndConfig *config;
//@property (nonatomic, copy, nullable) ApeiFrontProgressCallback callback;
//
//- (instancetype)initWithConfig:(INSFrontEndConfig *)config;
//
//- (bool)run;
//- (void)cancel;
//- (void) saveResult: (NSString *)frontEndDataPath isDebug:(BOOL)isDebug;
//
//- (NSString*) getPerformance;
//
//@end

#endif /* INSAPeiFrontendAlgo_h */
