//
//  INSDiskCacheSetting.h
//  INSCoreMedia
//
//  Created by hongva on 2025/8/8.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSDiskCacheSetting_h
#define INSDiskCacheSetting_h

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, INSCacheCategory);


@interface INSDiskCacheSetting : NSObject

// set max directory size limit
// size = 0 is unlimited
+ (void)SetDirectorySizeLimitStaticWith:(INSCacheCategory)category size:(int64_t)size;

+ (int64_t)GetDirectorySizeLimitStaticWith:(INSCacheCategory)category;

@end

#endif /* INSDiskCacheSetting_h */
