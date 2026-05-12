//
//  INSAnalyzeConfigAutoEditorV3.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/21.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSAutoEditorV3.h"
#import "INSAnalyzeConfigBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzeConfigAutoEditorV3 : INSAnalyzeConfigBase

- (instancetype)init;
// 单鱼眼、自由比例等使用球模型渲染的素材按需配置fov、distance
@property (nonatomic) double fov;
@property (nonatomic) double distance;
@property (nonatomic) double fps;
@property (nonatomic) double durationMs;
@property (nonatomic, strong) NSArray <NSURL *> *urls;
@property (nonatomic, strong) INSAnalyzeRenderInfo *renderInfo;
@property (nonatomic, strong) INSAutoEditorV3Info *inputInfo;

@end


NS_ASSUME_NONNULL_END
