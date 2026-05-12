//
//  INSOutputVideo.h
//  INSCoreMedia
//
//  Created by Jormungand on 2023/4/1.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSOutputVideo : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property(nonatomic) NSURL* url;
@property(nonatomic) NSNumber* start_ms;
@property(nonatomic) NSNumber* end_ms;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithUrl:(NSURL*)url StartMs:(NSNumber*)start_ms EndMs:(NSNumber*)end_ms;

@end

NS_ASSUME_NONNULL_END
