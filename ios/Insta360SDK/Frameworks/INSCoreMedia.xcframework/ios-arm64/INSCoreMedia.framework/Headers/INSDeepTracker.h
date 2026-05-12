//
//  INSDeepTracker.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/18.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSDeepTrackerState) {
    INSDeepTrackerStateUnIntialized,
    INSDeepTrackerStateReady,
    INSDeepTrackerStateTracking,
    INSDeepTrackerStateTerminated,
};

@class INSDeepTrackerConfiguration;
@interface INSDeepTracker : NSObject

@property (nonatomic, readonly) INSDeepTrackerConfiguration *configuration;

/// 用于预识别到的位置，相对屏幕render view的位置
@property (nonatomic, readonly) CGRect roiRect;
/// 用于追踪的离屏渲染的宽度
@property (nonatomic, readonly) int trackerWidth;

@property (nonatomic, copy, readonly) void(^block)(BOOL, CGRect);

@property (nonatomic, readonly) INSDeepTrackerState state;

- (instancetype)init NS_UNAVAILABLE;
- (nullable instancetype)initWithConfiguration:(INSDeepTrackerConfiguration *)configuration
                                            ROI:(CGRect)roiRect
                               trackRenderWidth:(int)trackerWidth
                                          block:(void(^)(BOOL isValid, CGRect rect))block;

@end

NS_ASSUME_NONNULL_END
