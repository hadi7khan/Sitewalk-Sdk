//
//  INSMulticam2.h
//  INSCoreMedia
//
//  Created by apple on 2023/12/17.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSTimeRange.h"
#import "INSDisplayConfigManager.h"
#import "INSCoreMedia/INSAsset.h"

NS_ASSUME_NONNULL_BEGIN
@class INSLookHerePoint;
@class INSExtraHighlightData;
@class INSStabilizer;
@interface INSMulticam2 : NSObject

+(nullable NSArray<INSLookHerePoint*>*)lookHerePointsWithExtraHighlightData:(INSExtraHighlightData*)data
                                                                 stabilizer:(INSStabilizer*)stabilizer
                                                                      asset:(INSAsset *)asset
                                                                    display:(INSDisplay*)display 
                                                               displayValue:(INSDisplayValue*)displayValue
                                                        transformDurationMs:(double)durationMs;

+(nullable NSArray<INSTimeRange*>*)timeRangesWithExtraHighlightData:(INSExtraHighlightData*)data;

+(NSArray<INSLookHerePoint*>*)lookHerePointsLens1WithStabilizer:(INSStabilizer*)stabilizer
                                                          asset:(INSAsset *)asset 
                                                        display:(INSDisplay*)display
                                                   displayValue:(INSDisplayValue*)displayValue
                                                    startTimeMs:(double)startTime endTimeMs:(double)endTime ;

+(NSArray<INSLookHerePoint*>*)lookHerePointsLens2WithStabilizer:(INSStabilizer *)stabilizer
                                                          asset:(INSAsset *)asset
                                                        display:(INSDisplay *)display
                                                   displayValue:(INSDisplayValue *)displayValue
                                                    startTimeMs:(double)startTime endTimeMs:(double)endTime;

+(NSArray<INSLookHerePoint*>*)lookHerePointsLens1WithStabilizer:(INSStabilizer*)stabilizer 
                                                          asset:(INSAsset *)asset
                                                        display:(INSDisplay*)display
                                                   displayValue:(INSDisplayValue*)displayValue
                                                    startTimeMs:(double)startTime
                                                      endTimeMs:(double)endTime
                                                       timestep:(double)timestep;

+(NSArray<INSLookHerePoint*>*)lookHerePointsLens2WithStabilizer:(INSStabilizer *)stabilizer 
                                                          asset:(INSAsset *)asset
                                                        display:(INSDisplay *)display
                                                   displayValue:(INSDisplayValue *)displayValue
                                                    startTimeMs:(double)startTime
                                                      endTimeMs:(double)endTime
                                                       timestep:(double)timestep;


@end

NS_ASSUME_NONNULL_END
