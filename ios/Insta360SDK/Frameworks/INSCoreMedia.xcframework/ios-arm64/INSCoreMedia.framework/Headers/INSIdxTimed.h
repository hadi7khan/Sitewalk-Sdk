//
//  INSIdxTimed.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/9/25.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// @brief INSIdxTimed 为了支持循环录影定义出来的更通用的时间戳结构
///        继承NSSecureCoding协议，方便App持久化时间数据，防止自动成片多个片段seek时需要反复计算调用时间戳
@interface INSIdxTimed : NSObject<NSSecureCoding>

@property (nonatomic) int segIndex;                 /// 循环录影子片段片段segment index

@property (nonatomic) double segTimeMs;         /// 每个循环录影子片段内的时间戳

@property (nonatomic) double clipSrcTimeMs;        /// clip 中的时间戳，在所有子片段之间也是递增的，即我们常规认知中的src time


- (instancetype)initWithSegTimeMs:(double)segTimeMs; /// init with segIndex = 0 clipSrcTimeMs = segTimeMs

- (instancetype)initWithSegIndex:(int)segIndex segTimeMs:(double)segTimeMs;  /// init with clipSrcTimeMs = segTimeMs

- (instancetype)initWithSegIndex:(int)segIndex segTimeMs:(double)segTimeMs clipSrcTimeMs:(double)clipSrcTimeMs; /// designed init

@end

NS_ASSUME_NONNULL_END
