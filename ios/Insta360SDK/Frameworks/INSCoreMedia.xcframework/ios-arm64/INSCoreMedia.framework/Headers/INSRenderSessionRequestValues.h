//
//  INSRenderSessionRequestValues.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/1.
//  Copyright © 2023 insta360. All rights reserved.
//


/// 暂时存储无处放置的 request value定义（除了INSStabilizer，INSRenderModelType等对象）

#import <INSCoreMedia/INSCutsceneClipReq.h>
#import <INSCoreMedia/INSMultiviewInfoReq.h>
#import <INSCoreMedia/INSStabilizerReq.h>
#import <INSCoreMedia/INSRenderModelTypeReq.h>
#import <INSCoreMedia/INSFiltersInfo.h>


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSRenderSourceQueueMode)  {
    INSRenderSourceQueueModeFIFO,
    INSRenderSourceQueueModeMailBox,
};

typedef INSRenderSourceQueueMode INSRenderSourceQueueModeReq;
typedef INSRenderSourceQueueMode INSRenderSourceQueueModeRes;

NS_ASSUME_NONNULL_END
