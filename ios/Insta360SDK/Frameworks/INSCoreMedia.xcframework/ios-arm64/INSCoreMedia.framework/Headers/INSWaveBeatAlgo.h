//
//  WaveBeatAlgo.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2022/11/7.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSMusicInterval : NSObject
// 单位是秒
@property (nonatomic, assign) float startTime;
// 单位是秒
@property (nonatomic, assign) float endTime;

- (instancetype)init;
- (instancetype)initWithStartTime:(float)startTime endTime:(float)endTime;
@end

@interface INSWaveBeatParm : NSObject

@property (nonatomic, copy) NSString *wavPath;
@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* modelIDPathList;
@property (nonatomic, assign) float clipCnt;
// 单位是秒
@property (nonatomic, assign) float clipAverageDuration;
@property (nonatomic, strong) INSMusicInterval *musicInterval;

- (instancetype)initWithWavPath:(NSString *)wavPath modelIDPathList:(NSArray<INSModelIDPath*>*)modelIDPathList clipCnt:(float)clipCnt clipAverageDuration:(float)clipAverageDuration musicInterval:(INSMusicInterval *)musicInterval;

@end

@interface INSBeatRange : NSObject
// 单位是秒
@property (nonatomic, assign) float rangeStartTime;
// 单位是秒
@property (nonatomic, assign) float rangeEndTime;
- (instancetype)initWithStartTime:(float)startTime endTime:(float)endTime;
-(NSString *)description;
@end

@interface INSWaveBeatOut : NSObject
- (instancetype)init;
@property (nonatomic, strong) NSMutableArray<INSBeatRange *>* beatRanges;
@end

@interface INSWaveBeatAlgo : NSObject
- (int)process:(INSWaveBeatParm*)parmIn waveBeatOut:(INSWaveBeatOut *)output;
@end

NS_ASSUME_NONNULL_END
