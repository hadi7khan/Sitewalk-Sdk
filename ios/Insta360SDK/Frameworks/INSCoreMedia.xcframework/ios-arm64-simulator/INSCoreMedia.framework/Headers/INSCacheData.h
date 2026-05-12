//
//  INSCacheData.h
//  INSCoreMedia
//
//  Created by Jormungand on 2023/4/27.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSPair.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSCacheData : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property(nonatomic) NSURL* url;
@property(nonatomic) NSArray* frame_cuts_list; // INSPair 二维数组
@property(nonatomic) NSArray* frame_cuts_list_backup; // INSPair 二维数组
@property(nonatomic) NSArray* index_to_time; // 一维double数组

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithUrl:(NSURL*)url
              FrameCutsList:(NSArray*)frame_cuts_list
        FrameCutsListBackup:(NSArray*)frame_cuts_list_backup
                IndexToTime:(NSArray*)index_to_time;

@end

NS_ASSUME_NONNULL_END
