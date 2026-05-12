//
//  INSMediaSampleMeta.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/8/17.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

extern int const kInvalidClipIndex;

//extern double const kInvalidTimestamp;
@class INSIdxTimed;
@interface INSMediaSampleMeta : NSObject <NSSecureCoding>

@property (nonatomic, readonly, copy) NSString *uniqueName;

@property (nonatomic, readonly) int clipIndex;

@property (nonatomic, readonly) double srcTimeMs;

@property (nonatomic, readonly) double srcProgressTimeMs;

@property (nonatomic, readonly) double mediaTimeMs;

@property (nonatomic, readonly) double repeatMediaTimeOffsetMs;

/// segment format time
@property (nonatomic, readonly) INSIdxTimed *segmentIdxTime;

/// the same with segmentIdxTime.segIndex
@property (nonatomic, readonly) int segmentIndex;

/// the same with segmentIdxTime.timeMs
@property (nonatomic, readonly) double segmentSrcTime;

/// 副码流标识，当optionalFlag为1时标记为副码流
@property (nonatomic, readonly) int optionalFlag;
// dual asset track may be add as a render track(5.7K),
// this member decided the sample from which one
/// 5.7k中的第几路流， 如果是5.7k，则第一路流为0，第二路流为1
@property (nonatomic, readonly) int partClipIndex;

// if the frame is a group of images from multiple tracks(5.7k), how many parts
// for 5.7K, partCount = 2, for other common video, partCount = 1
@property (nonatomic, readonly) int partCount;


@property (nonatomic, readonly) double rotate;

@property (nonatomic, readonly) NSMutableDictionary* framedata;

- (void)updateMetaWithName:(NSString *)uniqueName
         clipIndex:(int)clipIndex
         srcTimeMs:(double)srcTimeMs
 srcProgressTimeMs:(double)srcProgressTimeMs
       mediaTimeMs:(double)mediaTimeMs
repeatMediaTimeOffsetMs:(double)repeatMediaTimeOffsetMs
          idxTimed:(INSIdxTimed *)idxTime;

- (void)updateMetaWithSrcTimeMs:(double)srcTimeMs
                    mediaTimeMs:(double)mediaTimeMs;

@end

NS_ASSUME_NONNULL_END
