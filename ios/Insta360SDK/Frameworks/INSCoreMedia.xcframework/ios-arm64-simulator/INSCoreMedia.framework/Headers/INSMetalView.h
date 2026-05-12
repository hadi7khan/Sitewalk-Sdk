//
//  INSMetalView.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/2.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>
#import "INSPlayerProtocol.h"


NS_ASSUME_NONNULL_BEGIN
@class INSHybridRender;
@class INSDeepTracker;
@protocol INSRenderModelUpdate;
@interface INSMetalView : UIView<INSDisplayDelegate>

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithFrame:(CGRect)frame render:(INSHybridRender *)render;
- (void)destory;

@property (nonatomic, strong, readonly) INSHybridRender *render;
@property (nonatomic, weak) id<INSRenderModelUpdate> renderModelDelegate;
@property (nonatomic, strong, nullable) INSDeepTracker *tracker;

@end

NS_ASSUME_NONNULL_END
