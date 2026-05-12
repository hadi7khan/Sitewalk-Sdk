//
//  INSPanoTransPlusAnimationParam.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/7/31.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSFovInterpCurveTool.h"

NS_ASSUME_NONNULL_BEGIN

@class INSClip;
@class INSMultipleConverter;
@class INSDisplayValue;
@class INSProjectionInfo;

@interface INSPanoTransPlusAnimationParam : NSObject
@property (nonatomic, strong) NSURL *jsonUrl;
/// @bref 进转场点的mediaTime
@property (nonatomic) double startMediaTimeMs;
/// @bref 出转场点的mediaTime
@property (nonatomic) double endMediaTimeMs;
/// @bref 进转场点的projectionInfo，这个参数的作用是为了保证转场动画和默认打点数据的衔接处不发生视角突变
@property (nonatomic, strong) INSProjectionInfo *startProjectionInfo;
/// @bref 出转场点的projectionInfo，同上
@property (nonatomic, strong) INSProjectionInfo *endProjectionInfo;
@end

NS_ASSUME_NONNULL_END
