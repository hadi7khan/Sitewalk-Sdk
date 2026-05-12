//
//  INSAPeiFrontendAlgo.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/1/7.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSApeiCyclingAlgo_h
#define INSApeiCyclingAlgo_h

#import "INSVideoAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSDebugConfig.h"
#import "INSSceneModelMap.h"
#import <Foundation/Foundation.h>
@interface INSCyclingConfig : NSObject
//
//@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;
//@property (nonatomic, strong, nullable) INSStabilizer *stabilizer;
@property (nonatomic, copy, nullable) NSString *stabCachePath;
@property (nonatomic, nonnull, strong) NSArray<NSString *> *urls;
@property (nonatomic, strong) INSDebugConfig *debugConfig;
@property (nonatomic, assign) bool parallel;//抽帧并行运行,默认false
@property (nonatomic, strong, nullable) INSAlgoRenderConfig *renderConfig;
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPaths;
@end

//@interface INSApeiCyclingAlgo : NSObject
//
//typedef void (^ApeiCyclingProgressCallback)(double progress);
//
//@property (nonatomic, strong ) INSCyclingConfig *config;
//@property (nonatomic, copy, nullable) ApeiCyclingProgressCallback callback;
//
//- (instancetype)initWithConfig:(INSCyclingConfig *)config;
//
//- (bool)run;
//- (void)cancel;
//- (void) saveResult: (NSString *)frontEndDataPath isDebug:(BOOL)isDebug;
//
//- (NSString*) getPerformance;
//
//@end

#endif /* INSApeiCyclingAlgo */
