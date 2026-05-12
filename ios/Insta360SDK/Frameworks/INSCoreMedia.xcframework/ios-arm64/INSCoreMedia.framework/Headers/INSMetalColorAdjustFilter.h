//
//  INSMetalColorAdjustFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSMetalFilter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMetalColorAdjustFilter : INSMetalFilter

@property (nonatomic) bool async;
- (instancetype)initWithAsync:(bool)async;

@end



NS_ASSUME_NONNULL_END
