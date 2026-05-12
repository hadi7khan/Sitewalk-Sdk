//
//  INSSessionProtocol.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderSessionResult.h"
#import "INSRenderSessionRequest.h"

NS_ASSUME_NONNULL_BEGIN
@class INSMediaSampleMeta;
typedef void (^SessionCompletion)(NSError * _Nullable error);

@protocol INSRenderSession <NSObject>

- (void)startRunningWithCompletion:(nullable SessionCompletion)completion;

- (void)startRunningWithCompletion:(nullable SessionCompletion)completion useNewPlayPage:(bool)useNewPlayPage;

- (void)stopRunningWithCompletion:(nullable SessionCompletion)completion;

- (bool)stopRunningInMainThread;

- (void)commitRequest:(INSRenderSessionRequest *)request;

- (BOOL)isRunning;

- (void)pause;

- (void)clearSourceAndPause:(BOOL)needPause;

- (void)resume;

@end


@protocol INSRenderSessionDelegate <NSObject>
@required

- (void)session:(id <INSRenderSession>)session updateWithResult:(INSRenderSessionResult *)result request:(INSRenderSessionRequest * _Nullable)request;

- (void)session:(id <INSRenderSession>)session completeWithResult:(INSRenderSessionResult *)result;
@optional
- (void)session:(id <INSRenderSession>)session completeWithMeta:(INSMediaSampleMeta *)meta;

@end

NS_ASSUME_NONNULL_END
