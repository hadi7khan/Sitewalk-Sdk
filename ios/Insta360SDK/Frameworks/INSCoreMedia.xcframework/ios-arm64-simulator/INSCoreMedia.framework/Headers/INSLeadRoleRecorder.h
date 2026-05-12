//
//  INSLeadRoleRecorder.h
//  INSCoreMedia
//
//  Created by HFY on 2019/9/10.
//  Copyright © 2019 insta360. All rights reserved.
//

#import <INSCoreMedia/INSCoreMedia.h>

NS_ASSUME_NONNULL_BEGIN
@class INSTrackerSequence;
@interface INSLeadRoleRecorder : INSScreenRecorder

- (nullable instancetype)initWithTrackerSequence:(INSTrackerSequence *)trackerSequence startTime:(double)startTimeMs endTimeMs:(double)endTimeMs;

/**
 * 如果内部第一个数据大于此时间，会重复第一个数据到这个时间
 */
- (void) expandHeaderDataWithTimestamp:(double)srcTimeMs;
/**
 * 如果内部最后一个数据小于此时间，会重复最后一个数据到这个时间
 */
- (void) expandTailDataWithTimestamp:(double)srcTimeMs;

@end

NS_ASSUME_NONNULL_END
