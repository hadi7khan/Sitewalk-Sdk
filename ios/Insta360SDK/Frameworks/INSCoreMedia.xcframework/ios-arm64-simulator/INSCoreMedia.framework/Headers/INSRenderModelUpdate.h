//
//  INSRenderModelUpdate.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@class INSRenderModel;
@class INSSampleGroup;
@class INSHybridRender;
@protocol INSDisplayDelegate;


/// 提供了一组接口，在渲染一帧之前，可以对renderModel更新
@protocol INSRenderModelUpdate <NSObject>

@optional

- (void)renderDelegate:(id<INSDisplayDelegate>)renderDelegate willRenderNewClip:(int)clipIndex;

- (void)renderDelegate:(id<INSDisplayDelegate>)renderDelegate willRenderCutScenePrevClip:(int)prevClipIndex newClip:(int)newClipIndex;

- (void)onFrameRender:(INSSampleGroup *)sampleGroup DEPRECATED_MSG_ATTRIBUTE("Please use -renderDelegate:onFrameRender:");

- (void)renderDelegate:(id<INSDisplayDelegate>)renderDelegate onFrameRender:(INSSampleGroup *)sampleGroup;

- (void)onCutSceneFrameRender:(INSSampleGroup *)sampleGroup DEPRECATED_MSG_ATTRIBUTE("Please use -renderDelegate:onCutSceneFrameRender:");

- (void)renderDelegate:(id<INSDisplayDelegate>)renderDelegate onCutSceneFrameRender:(INSSampleGroup *)sampleGroup;

// TODO: rendermodel支持动态更新bmg的renderModel
- (void)onRender:(INSRenderModel *)renderModel sampleGroup:(INSSampleGroup *)sampleGroup;

@end

NS_ASSUME_NONNULL_END
