//
//  INSMetalBlurFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSMetalFilter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMetalBlurFilter : INSMetalFilter

@property (nonatomic) float blurSize;
@property (nonatomic) float downsamplingFactor;

@end

#define BLUR_FILTER_SET_SHARED_PROPERTIES(); \
filter->SetBlurSize(self.blurSize); \
filter->SetDownSamplingFactor(self.downsamplingFactor);

NS_ASSUME_NONNULL_END
