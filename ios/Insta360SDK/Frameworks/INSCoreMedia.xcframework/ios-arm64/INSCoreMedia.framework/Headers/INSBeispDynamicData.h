//
//  INSBeispDynamicData.h
//  INSCoreMedia
//
//  Created by zhou on 2025/4/22.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSBeispDynamicData : NSObject

@property (nullable, nonatomic) NSData *data;

- (instancetype)init NS_UNAVAILABLE;

- (nullable instancetype)initWithData:(NSData *)tData;


@end

NS_ASSUME_NONNULL_END
