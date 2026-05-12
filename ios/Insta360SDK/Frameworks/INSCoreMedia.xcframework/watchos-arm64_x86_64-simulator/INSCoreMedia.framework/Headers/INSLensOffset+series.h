//
//  INSLensOffset+series.h
//  INSCoreMedia
//
//  Created by kahn on 2018/11/30.
//  Copyright © 2018 insta360. All rights reserved.
//

#import "INSLensOffset.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSLensOffset (series)

- (BOOL)isNanoSeries;
- (BOOL)isOneSeries;
- (BOOL)isOneXSeries;
- (BOOL)isVR180Series;
- (BOOL)isWearableSeries;
- (BOOL)isOneRSeries;
- (BOOL)isOneX2Series;
- (BOOL)isOneHSeries;
- (BOOL)isGo2Series;
- (BOOL)isOneRsSeries;
- (BOOL)isProtectLuminance;
@end

NS_ASSUME_NONNULL_END
