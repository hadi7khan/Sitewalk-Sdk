//
//  INSFovEyePointRatioFilter.h
//  INSCoreMedia
//
//  Created by Moonstar on 2025/5/28.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@interface INSFovEyePointRatioFilter : NSObject

- (instancetype)init;


- (void) feedCurrentRatio:(float)currentRatio;


- (float) getCurrenRatio:(float)ratio;


- (void) forceFillAll:(float)ratio;

@end

NS_ASSUME_NONNULL_END
