//
//  INSFreeCapture.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/25.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSScreenRecorder.h"
#import "INSDisplay.h"

NS_ASSUME_NONNULL_BEGIN

// 存放一些杂项参数
@interface INSFreeCaptureSetting : NSObject
@property (nonatomic) NSNumber *endTimeMs;
@property (atomic, strong) INSDisplay *display;
@end

typedef NS_ENUM(NSInteger, INSFreeCaptureFinishState) {
    INSFreeCaptureFinishStateManually = 1,
    INSFreeCaptureFinishStateReachEnd = 2,
    INSFreeCaptureFinishStateInterrupt = 3,
    INSFreeCaptureFinishStateFailed = 4,
};

// 存放录制的modelStates
@interface INSFreeCaptureRes : NSObject
- (instancetype)init NS_UNAVAILABLE;
@property (nonatomic) INSFreeCaptureFinishState finishState;
@property (nonatomic, strong) INSScreenRecorder *screenRecorder;
@end

NS_ASSUME_NONNULL_END
