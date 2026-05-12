//
//  INSRenderSessionResultValues.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/1.
//  Copyright © 2023 insta360. All rights reserved.
//

/// 暂时存储无处放置的 request value定义（除了INSStabilizer，INSRenderModelType等对象）
#import <Foundation/Foundation.h>
#import "INSNewClipRes.h"
#import "INSCutsceneClipRes.h"
#import "INSFreeCapture.h"


NS_ASSUME_NONNULL_BEGIN


@interface INSRenderSessionResultDeepTrackerResult : NSObject

@property (nonatomic) CGRect targetPosition;

@property (nonatomic) double timestamp;

@property (nonatomic) int state;

@end

@interface INSRenderSessionResultValues : NSObject

@end

NS_ASSUME_NONNULL_END
