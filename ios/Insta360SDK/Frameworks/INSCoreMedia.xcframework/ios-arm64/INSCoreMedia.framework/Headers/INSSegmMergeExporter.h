//
//  INSSegmMergeExporter.h
//  INSCoreMedia
//
//  Created by hzb on 2022/12/22.
//  Copyright © 2022 insta360. All rights reserved.
//

#ifndef INSSegmMergeExporter_h
#define INSSegmMergeExporter_h

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN


@interface Inputfile : NSObject
@property (nonatomic, copy) NSString * path;
@property (nonatomic, assign) double startMs;
@property (nonatomic, assign) double endMs;
@property (nonatomic, strong) NSArray<NSNumber *> *goalTimes;
- (instancetype)initWithPath:(NSString *)path startTime:(double)startMs endTime:(double)endMs;
- (instancetype)initWithPath:(NSString *)path startTime:(double)startMs endTime:(double)endMs goalTimes:(NSArray<NSNumber *> *)goalTimes;
@end

@interface INSSegmMergeExporter : NSObject
- (bool)processWithArray:(NSArray<Inputfile*>*)inputfiles outputUrl:(NSString *)outputUrl;
@end

NS_ASSUME_NONNULL_END

#endif /* INSSegmMergeExporter_h */
