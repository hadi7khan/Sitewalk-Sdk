//
//  INSAnimationTool.h
//  INSCoreMedia
//
//  Created by fwx on 2024/7/11
//


#import <UIKit/UIKit.h>
#import "INSCoreMediaSDK.h"
#import "INSScreenRecorder.h"
#import "INSTargetKeeper.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAnimationTool : NSObject

- (INSScreenRecorder *) getScreenRecorder:(INSDisplay*)display lookHerePoint:(INSLookHerePoint*) lookHerePoint startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;

- (nullable INSScreenRecorder *) getScreenRecorder:(INSDisplay*)display majorID:(int) majorID targetKeep:(INSAutoPanoCutTargetKeeper*) targetKeep fps:(double) fps startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;

- (nullable INSScreenRecorder *) getScreenRecorder:(INSDisplay*)display target:(INSAutoPanoCutTarget*) target fps:(double) fps startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;

- (nullable INSScreenRecorder *) getScreenRecorder2:(INSDisplay*)display target:(INSAutoPanoCutTarget*) target fps:(double) fps startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;


@end

NS_ASSUME_NONNULL_END
