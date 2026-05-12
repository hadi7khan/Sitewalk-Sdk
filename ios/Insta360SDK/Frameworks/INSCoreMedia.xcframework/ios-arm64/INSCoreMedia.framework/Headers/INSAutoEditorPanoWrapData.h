//
//  INSAutoEditorPanoWrapData.h
//  INSCoreMedia
//
//  Created by HFY on 2022/7/23.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@interface INSAutoEditorPanoWrapData : NSObject



@end

@interface INSAutoEditorPanoFilm : NSObject

// 临时方案，暂时存储用户传进来的存储路径
@property (nonatomic, copy) NSString *filmJsonPath;

@property (nonatomic, copy) NSString *stapleJsonPath;

@end



// animation最终结果

@class INSTimeScale;

typedef NSString* INSAutoEditorPanoClipKey;

typedef NS_ENUM(NSInteger, INSAutoEditorPanoClipType) {
    INSAutoEditorPanoClipTypeNormal = 0,
    INSAutoEditorPanoClipTypeForward = 1,
    INSAutoEditorPanoClipTypeTarget2Target = 2,
    INSAutoEditorPanoClipTypeForward2Target = 3,
    INSAutoEditorPanoClipTypeHero = 4,
    INSAutoEditorPanoClipTypePerson = 5,
    INSAutoEditorPanoClipTypeAnimal = 6,
    INSAutoEditorPanoClipTypeSaliency = 7,
};

@interface INSAutoEditorPanoAnimatedWrap : NSObject<NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) NSData *basicAnimatedData;

@property (nonatomic, nullable) NSData *montageAnimatedData;

@end

@interface INSAutoEditorPanoClip : NSObject<NSCopying, NSMutableCopying, NSSecureCoding>

/// The identity you set in datasource
@property (nonatomic, copy) NSString *sourceVideoIdentifier;

/// The source video total duration in ms you set in datasource
@property (nonatomic) double sourceVideoDurationMs;

/// The recommend start time for setting INSFileClip
@property (nonatomic) double startSrcTimeMs;

/// The recommend end time for setting INSFileClip
@property (nonatomic) double endSrcTimeMs;

/// The recommend timescale info for setting INSFileClip, The property repeatToFps = 0 and videoKeyframeOnly = NO, motify if you need. but you CANNOT motify the time info and factor.
/// the timestamp only valid for [startSrcTimeMs, endSrcTimeMs]
@property (nonatomic) NSArray<INSTimeScale *> *timescales;

/// The endCutDurationMs for setting INSFileClip
@property (nonatomic) double endCutsceneDurationMs;

/// clip可以支持到的最小开始时间
@property (nonatomic) double minSrcTimeMs;

/// clip可以支持到的最大结束时间
@property (nonatomic) double maxSrcTimeMs;


/// key of this clip, use the key to decide which clip's animation you want.
/// for montage，there is a static value kINSAutoEditorPanoClipMontage
@property (nonatomic) INSAutoEditorPanoClipKey key;

/// clip 类型，指该段clip中主体目标运镜方式
@property (nonatomic) INSAutoEditorPanoClipType type;

/// 所有片段都可以trim，但是adjustable为true时，才能向外trim，但是最多trim到
@property (nonatomic) BOOL adjustable;

/// 动画数据
@property (nonatomic) INSAutoEditorPanoAnimatedWrap *animatedWrap;


@end


@interface INSAutoEditorPanoResult : NSObject<NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) NSArray<INSAutoEditorPanoClip *> *clips;

// 表示是否可以用clips配置成montage
@property (nonatomic) BOOL hasMontage;

@end

NS_ASSUME_NONNULL_END
