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

@interface INSAnalyzerConfigHeroFollowInfo : NSObject

@property (nonatomic)INSAnalyzeRenderInfo* renderInfo;

@property (nonatomic, strong) NSArray<NSString*>* urls;

@property (nonatomic, copy) NSString *outputJsonPath;

@property (nonatomic) int frameWidth;

@property (nonatomic) int frameHeight;

@property (nonatomic) double duration;

@property (nonatomic) BOOL visualDebug;

@property (nonatomic) BOOL logOn;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

@property (nonatomic, copy) NSString* debugPath;

@property (nonatomic) BOOL isRefine;

@end

@interface INSAnalyzerConfigHeroFollow : INSAnalyzeConfigBase

@property (nonatomic, strong) INSAnalyzerConfigHeroFollowInfo* heroFollowInfo;


- (instancetype)init;


@end


NS_ASSUME_NONNULL_END
