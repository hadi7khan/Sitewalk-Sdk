//
//  INSMetalColorRestorationUnderWaterFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/23.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSMetalColorAdjustFilter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMetalColorRestorationUnderWaterFilter : INSMetalColorAdjustFilter
@property (nonatomic, copy) NSString *lutfile;
@end
NS_ASSUME_NONNULL_END
