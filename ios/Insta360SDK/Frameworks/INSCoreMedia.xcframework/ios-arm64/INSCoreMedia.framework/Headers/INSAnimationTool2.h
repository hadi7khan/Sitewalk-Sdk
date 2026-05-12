//
//  INSAnimationTool2.h
//  INSCoreMedia
//
//  Created by fwx on 2024/7/11
//


#import <UIKit/UIKit.h>
#import "INSCoreMediaSDK.h"
#import "INSScreenRecorder.h"
#import "INSTargetKeeper.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAnimationTool2 : NSObject

- (INSScreenRecorder *) getScreenRecorder:(INSDisplay*)display lookHerePoint:(INSLookHerePoint*) lookHerePoint startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;

- (INSScreenRecorder *) getScreenRecorder:(INSDisplay*)display lookHerePointArr:(NSArray<INSLookHerePoint*>*) lookHerePointArr startTimeMs:(double) startTimeMs endTimeMs:(double) endTimeMs;

@end

NS_ASSUME_NONNULL_END
