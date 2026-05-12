//
//  INSExporter2Source.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSBgmSource;
@class INSBgmClip;
@class INSBgmConfig;
@class INSClip;


@class INSExporter2Audio;
@class INSExporter2Video;
@interface INSExporter2Source : NSObject

@property (nonatomic, strong, readonly) INSExporter2Video *videoSource;

@property (nonatomic, strong, readonly, nullable) INSExporter2Audio *audioSource;

- (instancetype)initWithVideoSource:(INSExporter2Video *)videoSource audioSource:(INSExporter2Audio * _Nullable)audioSource;




///!!!! The properties and functions will be removed in future version.
@property (nonatomic, strong) NSArray<INSClip*>* videoClips DEPRECATED_MSG_ATTRIBUTE("Use  videoSource instead");

@property (nonatomic, strong, readonly, nullable) INSBgmSource *bgm DEPRECATED_MSG_ATTRIBUTE("Use audioSource instead");

@property (nonatomic, strong, readonly, nullable) NSArray<INSBgmClip*> *audioEffectClips DEPRECATED_MSG_ATTRIBUTE("Use audioSource instead");

- (instancetype)initWithVideoClips:(NSArray<INSClip*>*)videoClips bgmClip:(INSBgmClip * _Nullable)bgmClip DEPRECATED_MSG_ATTRIBUTE("Use -initWithVideoClips:audio: instead.");

- (instancetype)initWithVideoClips:(NSArray<INSClip*>*)videoClips bgm:(NSArray<INSBgmConfig*> * _Nullable)bgms weight:(double)weight DEPRECATED_MSG_ATTRIBUTE("Use -initWithVideoClips:audio: instead.");

@end

NS_ASSUME_NONNULL_END
