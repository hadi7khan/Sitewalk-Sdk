//
//  INSAnalyzerConfigHero.h
//  INSCoreMedia
//
//  Created by insta360 on 2025/1/6.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSSceneModelMap.h"
#import "INSAnalyzeConfigBase.h"

NS_ASSUME_NONNULL_BEGIN

@class INSExtraGyroData;

@interface INSAnalyzerConfigHeroFollowInfoV2 : NSObject

@property (nonatomic)INSAnalyzeRenderInfo* renderInfo;

@property (nonatomic, strong) NSArray<NSString*>* urls;

@property (nonatomic, copy) NSString *outputJsonPath;

@property (nonatomic) double duration;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

@property (nonatomic, copy) NSString* detModelPath;   // 路径传入

@property (nonatomic) BOOL isCloud; // 是否是云素材 1M副码流

@property (nonatomic) float trimStartTime;

@property (nonatomic) float trimEndTime;

@property (nonatomic) BOOL isTrim;

@end

@interface INSAnalyzerConfigHeroFollowV2 : INSAnalyzeConfigBase

@property (nonatomic, strong) INSAnalyzerConfigHeroFollowInfoV2* heroFollowInfo;


- (instancetype)init;

+ (NSString*) getOutputJsonPath:(NSString*) rootPath;
@end


NS_ASSUME_NONNULL_END
