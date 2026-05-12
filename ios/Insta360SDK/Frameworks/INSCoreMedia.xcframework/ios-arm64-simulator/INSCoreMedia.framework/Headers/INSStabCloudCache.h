//
//  c.h
//  INSCoreMedia
//
//  Created by zhou on 2024/6/3.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSStabCloudCache_h
#define INSStabCloudCache_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSStabCloudCacheErrorCode) {
    INSStabCloudCacheLoadFail = -10001,
    INSStabCloudCacheNotLoad = -10002,
    INSStabCloudCachePathInvalid = -10003,
};

@interface INSStabCloudCache : NSObject

- (instancetype)init NS_UNAVAILABLE;

/// cloudStabCachePath, 下载到的云防抖数据
- (instancetype) initWithStabCachePath:(NSString *)cloudStabCachePath;

/// 从文件读取数据
- (nullable NSError *) load;

/// 转换成本地cache，如果需要trim，则先转换成本地缓存，再使用INSRuntimeStabBuilder创建防抖
- (nullable NSError *) transformToLocalCacheWithPath:(NSString *)localCachePath;

@end

NS_ASSUME_NONNULL_END

#endif /* INSStabCloudCache_h */
