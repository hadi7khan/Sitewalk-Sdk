//
//  INSSoundKey.h
//  INSCoreMedia
//
//  Created by 农怀恩 on 2023/6/16.
//  Copyright © 2023 insta360. All rights reserved.
//

#ifndef INSSoundKey_h
#define INSSoundKey_h

#import <Foundation/Foundation.h>
#import "INSFileClip.h"
#import "INSBgmSource.h"
#import "INSWaveBeatAlgo.h"


@interface INSSoundKeyVideoInfo : NSObject

- (instancetype) initWithPath:(NSString*)path startTime:(float)startTime duration:(float)duration;
///视频路径
@property (nonatomic, copy) NSString *videoPath;
///视频起始时间
@property (nonatomic, assign) float startTime;
///视频总时长
@property (nonatomic, assign) float duration;

@end


@interface INSSoundKeyParam : NSObject

- (instancetype) initWithVideoInfos:(NSArray<INSSoundKeyVideoInfo*>*)videoInfos
                     waveBeat:(INSWaveBeatOut*)waveBeat
                     musicPath:(NSString*)musicPath;
///音乐文件路径
@property (nonatomic, copy) NSString *musicPath;
///视频信息
@property (nonatomic, strong) NSArray<INSSoundKeyVideoInfo*> *videoInfos;
///音乐模版
@property (nonatomic, strong) INSWaveBeatOut* waveBeat;
///计算出的渲染最大速度。默认为3
@property (nonatomic, assign) float maxSpeed;
///对原始SoundKeys的放大系数。默认为50
@property (nonatomic, assign) float speedScale;
///输出时每个点的采样时间间隔（以变速后的视频时间计），单位为s。默认为0.25
@property (nonatomic, assign) float sampleTimeGap;
///是否按照初始化函数中的sampleTimeGap参数对速度点进行采样。默认为true
@property (nonatomic, assign) bool sampleTs;

@end


@interface INSSoundKeyResult : NSObject

-(instancetype)init;

@property (nonatomic, strong) INSBgmSource* bgmSource;

@property (nonatomic, strong) NSMutableArray<INSFileClip*>* fileClips;

@end


@interface INSSoundKey : NSObject

- (int)process:(INSSoundKeyParam*)param result:(INSSoundKeyResult*)result;

@end

#endif /* INSSoundKey_h */
