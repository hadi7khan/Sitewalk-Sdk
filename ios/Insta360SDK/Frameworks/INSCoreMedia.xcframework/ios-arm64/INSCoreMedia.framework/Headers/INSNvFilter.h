//
//  INSFaceFilterMeishe.h
//  INSCoreMedia
//
//  Created by HFY on 2020/12/15.
//  Copyright © 2020 insta360. All rights reserved.
//

#if !TO_B_SDK

#import <Foundation/Foundation.h>
#import "INSFaceBeautyFilter.h"


/// 1.由外部创建NvsEffect对象、判断是否安装了相应的package、执行安装与更新；外部管理NvsEffectSdkContext
/// 2.CoreMedia 只负责NvsEffectRenderCore接口的封装
/// 3.由app管理，effect集合的增删改，配置完成后，通过update设置过来即可

NS_ASSUME_NONNULL_BEGIN

@class NvsEffectRenderCore;
@class NvsEffectSdkContext;
@class NvsEffect;

typedef void (^RestartPlayerCallback)(void);

@interface INSNvFilter : NSObject


@property (nonatomic, readonly) int width;

@property (nonatomic, readonly) int height;

@property (nonatomic, readonly) NvsEffectSdkContext *effectContext;

@property (nonatomic, readonly) NSArray<NvsEffect *> *effects;

@property (nonatomic, readonly) CGSize contentSize __attribute((deprecated ("Nvfilter need not treat ContentMode specially any more.")));

@property (nonatomic, nullable) RestartPlayerCallback restartPlayerCallback;

- (instancetype)init NS_UNAVAILABLE;

/// 新渲染
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext;

/// 旧渲染
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext effectQueue:(dispatch_queue_t)effectQueue;
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext effectQueue:(dispatch_queue_t)effectQueue glContext:(EAGLContext *)renderContext width:(int)width height:(int)height;

- (void)resetFirstEffectTimeMs:(int64_t)firstEffectTimeMs;

- (BOOL)appendVideoEffect:(NvsEffect*)effect;

- (BOOL)removeRenderEffect:(NSString*)effectId;

- (BOOL)updateRenderEffects:(NSArray  * _Nullable)effects;

- (void)enableDebug:(BOOL)enableDebug;

- (void)setProjectDurationMs:(int64_t)projectDurationMs;

/// 释放当前持有的effect资源，可以降低内存
- (void)cleanTemporaryCache;

/// 释放当前的渲染帧资源，不会销毁资源，不包括effect
- (void)clearRenderCache;

- (void)resume;
- (void)stop;
- (void)cancel;

@end

NS_ASSUME_NONNULL_END

#else

// TOB-SDK
#import <Foundation/Foundation.h>
#import "INSFaceBeautyFilter.h"


NS_ASSUME_NONNULL_BEGIN

@class NvsEffectRenderCore;
@class NvsEffectSdkContext;
@class NvsEffect;

typedef void (^RestartPlayerCallback)(void);

// NvsEffectSdkContext
@interface NvsEffectSdkContext : NSObject
@end

// NvsEffect
@interface NvsEffect : NSObject
@end

// NvsVideoEffect
@interface NvsVideoEffect : NSObject
@end

// NvsEffectRenderCore
@interface NvsEffectRenderCore : NSObject
@end



// INSNvFilter
@interface INSNvFilter : NSObject

@property (nonatomic, readonly) int width;

@property (nonatomic, readonly) int height;

@property (nonatomic, readonly) NvsEffectSdkContext *effectContext;

@property (nonatomic, readonly) NSArray<NvsEffect *> *effects;

@property (nonatomic, readonly) CGSize contentSize __attribute((deprecated ("Nvfilter need not treat ContentMode specially any more.")));

@property (nonatomic, nullable) RestartPlayerCallback restartPlayerCallback;

- (instancetype)init NS_UNAVAILABLE;

/// 新渲染
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext;

/// 旧渲染
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext effectQueue:(dispatch_queue_t)effectQueue;
- (instancetype)initWithNvEffectContext:(NvsEffectSdkContext *)effectContext effectQueue:(dispatch_queue_t)effectQueue glContext:(EAGLContext *)renderContext width:(int)width height:(int)height;

- (void)resetFirstEffectTimeMs:(int64_t)firstEffectTimeMs;

- (BOOL)appendVideoEffect:(NvsEffect*)effect;

- (BOOL)removeRenderEffect:(NSString*)effectId;

- (BOOL)updateRenderEffects:(NSArray  * _Nullable)effects;

- (void)enableDebug:(BOOL)enableDebug;

- (void)setProjectDurationMs:(int64_t)projectDurationMs;

/// 释放当前持有的effect资源，可以降低内存
- (void)cleanTemporaryCache;

/// 释放当前的渲染帧资源，不会销毁资源，不包括effect
- (void)clearRenderCache;

- (void)resume;
- (void)stop;
- (void)cancel;

@end

NS_ASSUME_NONNULL_END

#endif
