//
//  INSTrackerSequence.h
//  INSCoreMedia
//
//  Created by HFY on 2019/10/11.
//  Copyright © 2019 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSScreenRecorderModel.h"
#import "INSDisplay.h"
#import "INSScreenRecorder.h"
NS_ASSUME_NONNULL_BEGIN
typedef NS_ENUM(NSInteger, INSTrackerSequenceHandSide) {
    INSTrackerSequenceHandSideNone = 0,
    INSTrackerSequenceHandSideLeft,
    INSTrackerSequenceHandSideRight
};

@class INSScreenRecorderModel;
@class INSScreenRecorder;
@class INSGyroFilterRecorder, PBTrackerSequence;
@interface INSTrackerSequence : NSObject <NSSecureCoding, NSCopying, NSMutableCopying>

// 目标名称
@property (nonatomic, copy) NSString *targetName;

// 目标id
@property (nonatomic) int64_t targetId;

// 该目标一共在多少帧内出现过
@property (nonatomic) int64_t targetShowCount;

// 当前目标出现时间区间的最小值
@property (nonatomic) double targetStartTimestamp;

// 当前目标出现时间区间的最大值
@property (nonatomic) double targetEndTimestamp;

// std::vector<ins::orientationState> data in ins::trackerSequence
//@property (nonatomic) NSData *orientationStateDatas;

@property (nonatomic) NSArray<INSScreenRecorderModel *> *recorderModels;

@property (nonatomic) INSTrackerSequenceHandSide handSide;

- (void)resetStartTimestamp:(double)timestamp;

- (void)discardHeaderDataWithTimestamp:(double)timestamp;

- (void)discardTailDataWithTimestamp:(double)timestamp;

/**
 * 如果内部第一个数据大于此时间，会重复第一个数据到这个时间
 */
- (void) expandHeaderDataWithTimestamp:(double)srcTimeMs;
/**
 * 如果内部最后一个数据小于此时间，会重复最后一个数据到这个时间
 */
- (void) expandTailDataWithTimestamp:(double)srcTimeMs;

- (nullable NSArray<NSArray<NSNumber *> *> *) getValidSections;

/// @brief 把recorder转换为INSTrackerSequence才能继续使用
/// @param targetName 需要根据追踪的目标的实际情况
/// @param targetId 需要调用者根据自己本次需要一次性转换多少个TrackerSequence到ProposalBuffer上.
+ (INSTrackerSequence *)trackerSequenceWithRecorderModelList:(NSArray<INSScreenRecorderModel *> *)recorderModelList targetName:(NSString *)targetName targetId:(int)targetId;

/// 内部使用 !!! 不合规
- (INSScreenRecorder *) getScreenRecorder:(INSDisplay *)display;

/// 内部更新旧的z-direction模式录制的数据
- (BOOL) upgradeOldZdirectionEditData:(INSGyroFilterRecorder *)gyroRecorder;

#pragma mark - PB Conversion

/// 转换为 PB 对象
- (PBTrackerSequence *)convertPBObjct;

/// 从 PB 对象创建实例
+ (nullable INSTrackerSequence *)trackerSequenceWithPBObjct:(PBTrackerSequence *)pbTrackerSequence;

@end

NS_ASSUME_NONNULL_END
