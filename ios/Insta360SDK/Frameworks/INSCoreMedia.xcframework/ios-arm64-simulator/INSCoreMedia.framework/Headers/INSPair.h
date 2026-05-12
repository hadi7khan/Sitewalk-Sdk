//
//  INSPair.h
//  INSCoreMedia
//
//  Created by Jormungand on 2023/4/27.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSPair : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) NSNumber* first;
@property (nonatomic) NSNumber* second;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithFirst:(NSNumber*)first Second:(NSNumber*)second;

- (BOOL)equals:(INSPair*)other;
- (NSString*)toString;

@end

NS_ASSUME_NONNULL_END
