//
//  INSMetalMirrorFlipFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSMetalFilter.h"
#import "INSWatermark.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMetalWaterMarkFilter : INSMetalFilter

- (instancetype) init;

- (void)setWaterMark:(INSWatermark *)waterMark;

- (void)setDisable:(BOOL)disable;

@end

NS_ASSUME_NONNULL_END
