//
//  INSFreeFootage.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/3/3.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

@class INSProjectionInfo;
@class INSGyroFilterRecorder;
NS_ASSUME_NONNULL_BEGIN

@interface INSFreeFootageSegmentSetting : NSObject

@property (nonatomic, strong) INSProjectionInfo *curProjectionInfo;
@property (nonatomic, assign) double curTimeMs;
@property (nonatomic, assign) double endTimeMs;
@property (nonatomic, assign) bool isHorizon; /// 默认是true

@end

@interface INSFreeFootageSegmentRes : NSObject
- (instancetype)init NS_UNAVAILABLE;
@property (nonatomic, strong, nullable) INSGyroFilterRecorder *recorder;
@end

NS_ASSUME_NONNULL_END
