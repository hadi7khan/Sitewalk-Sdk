//
//  INSInstaCameraSessionConfig.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2024/11/5.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>

typedef NS_ENUM(NSUInteger, INSInstaCameraSourceQueueMode) {
    INSInstaCameraSourceQueueModeMAILBOX = 0,
    INSInstaCameraSourceQueueModeFIFO = 1
};

NS_ASSUME_NONNULL_BEGIN

@interface INSInstaCameraSessionConfig : NSObject <NSCopying, NSMutableCopying>

@property (nonatomic, readonly) BOOL debug;
@property (nonatomic, readonly) BOOL useH265;
@property (nonatomic, readonly) float fps;
@property (nonatomic, readonly) int gyroSlideFrameCount;
@property (nonatomic, readonly) INSInstaCameraSourceQueueMode sourceQueueMode;
@property (nonatomic, readonly) BOOL checkCsd;
@property (nonatomic, readonly) BOOL resetWithError;

@end

@interface INSInstaCameraSessionMutableConfig : INSInstaCameraSessionConfig

@property (nonatomic, readwrite) BOOL debug;
@property (nonatomic, readwrite) BOOL useH265;
@property (nonatomic, readwrite) float fps; //default is 29.97
@property (nonatomic, readwrite) int gyroSlideFrameCount; //default is 0, must be set
@property (nonatomic, readwrite) INSInstaCameraSourceQueueMode sourceQueueMode;
@property (nonatomic, readwrite) BOOL checkCsd; //default is NO
@property (nonatomic, readwrite) BOOL resetWithError; //default is NO

@end

NS_ASSUME_NONNULL_END
