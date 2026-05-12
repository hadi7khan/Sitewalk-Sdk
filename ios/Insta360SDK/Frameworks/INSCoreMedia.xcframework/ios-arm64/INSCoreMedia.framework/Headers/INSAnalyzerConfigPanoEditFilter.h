//
//  INSAnalyzerConfigPanoEditFilter.h
//  INSCoreMedia
//
//  Created by kangzai on 2025/03/23.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSVideoAsset.h"
#import "INSAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSSceneModelMap.h"
#import "INSAnalyzeConfigBase.h"
NS_ASSUME_NONNULL_BEGIN

@class INSExtraGyroData;

@interface INSAnalyzerConfigPanoEditFilterConfig : NSObject

@property (nonatomic, copy) NSString *rootDir;

@property (nonatomic, assign) int64_t start;

@property (nonatomic, assign) int64_t end;

@property(nonatomic,nonnull ) INSAsset *asset;

@property(nonatomic) NSURL* cloudAnalyzeUrl;

@property(nonatomic,nonnull) INSStabilizer* stabilizer;
@property(nonatomic, copy) NSString* stabilizerPath;

@property (nonatomic) BOOL isRidingScene;

@property (nonatomic) BOOL useApei;

@property (nonatomic) BOOL isDebug;

@end




@interface INSAnalyzerConfigPanoEditFilter: INSAnalyzeConfigBase

- (instancetype)init;

- (NSData *)readBufferFromFile:(NSString *)path;
- (void)setConfig:(INSAnalyzerConfigPanoEditFilterConfig *)config;  //使用INSAnalyzerConfigPanoAEFrontInfo

@end


NS_ASSUME_NONNULL_END
