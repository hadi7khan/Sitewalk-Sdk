//
//  INSCutsceneClipReq.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/25.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSTransformMergeEffect.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSCutsceneClipReq : NSObject

@property (nonatomic) double startTimeMs; // transition time
@property (nonatomic) double durationMs;
@property (nonatomic) double panoAlphaStartTimeMs; //pano transition json, alpha transition
@property (nonatomic) double panoAlphaDurationMs;
@property (nonatomic,nullable,strong) INSTransformMergeEffect * transformMergeEffect;

///进入转场重建RenderModel时，是否需要复用当前的RenderModel作为CompositeRenderModel的prevRenderModel
@property (nonatomic) bool isReuseRenderModelForPrevious;


@end

NS_ASSUME_NONNULL_END
