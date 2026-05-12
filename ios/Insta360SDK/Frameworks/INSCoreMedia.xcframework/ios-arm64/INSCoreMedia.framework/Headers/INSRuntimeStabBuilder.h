//
//  INSRuntimeStabBuilder.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/12/7.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSRuntimeStabBuilder : NSObject

@property (nonatomic, readonly, copy) NSString *stabCachePath;

@property (nonatomic, readonly) double startTimeMs;

@property (nonatomic, readonly) double endTimeMs;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithStabCachePath:(NSString *)stabCachePath startTimeMs:(double)startTimeMs endTimeMs:(double)endTimeMs;

@end

NS_ASSUME_NONNULL_END
