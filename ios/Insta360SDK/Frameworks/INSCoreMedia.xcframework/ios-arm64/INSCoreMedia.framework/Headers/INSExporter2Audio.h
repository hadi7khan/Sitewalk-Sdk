//
//  INSExporter2Music.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/3/27.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

#import "INSBgmSource.h"

NS_ASSUME_NONNULL_BEGIN

/// audio effect (音效)， 对应之前的INSBgmClip
@interface INSExporter2AudioEffect : INSBgmConfig

/// 指的是添加的音频与视频文件的原始音轨的混合比例，和音量无关。默认为0
/// 音效的weight，每一段都有自己的weight，注意与bgm weight的区别，整个bgm轨道共用一个weight参数
@property (nonatomic) double weight;

@end

/// bmg（背景音乐），对应之前的INSBgmConfig
@interface INSExporter2BgmConfig : INSBgmConfig

/// 背景音乐是否循环播放，所谓循环，指的是如果音频比较短，播放完成时如果视频还没有结束，后面的音轨是否从音频文件头部重新播放, 默认false
@property (nonatomic) BOOL loop;

@end

@interface INSExporter2Audio : NSObject

@property (nonatomic) NSArray<INSExporter2BgmConfig *> *bgmConfigs;

@property (nonatomic) double bgmWeight;

@property (nonatomic) NSArray<INSExporter2AudioEffect *> *audioEffects;

- (instancetype)initWithBgmConfigs:(NSArray<INSExporter2BgmConfig *> * _Nullable)bgmConfigs bgmWeight:(double)bgmWeight audioEffects:(NSArray<INSExporter2AudioEffect *> * _Nullable)audioEffects;

@end

NS_ASSUME_NONNULL_END
