//
//  INSOffscreenRenderSession.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/7/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderSession.h"
#import "INSOffscreenMediaInput.h"
#import "INSExporter2Info.h"


NS_ASSUME_NONNULL_BEGIN

//@interface INSOffscreenRenderSessionSetting
//
//@property (nonatomic) int width;
//
//@property (nonatomic) int height;
//
//@end

@class INSRenderSessionRequest;
@class INSOffscreenMediaInput;
@class INSOffscreenRenderOutput;

@class INSSampleGroup;
@class INSMediaSample;

@interface INSOffscreenRenderSessionConfig : NSObject

/// **重要：** 是否内部创建渲染线程，如果为true，内部会创建渲染线程，调用者无需关心Session的Start \ Stop \ 以及render接口的线程管理；
/// 否则，调用者需要保证上述所有操作均在同一个线程，为了防止异常不好排查，内部采用了严厉的线程检查，也就是当该属性为false，但Start \ Stop \ 以及render之间做了线程切换，会断言。
/// 并且，会影响离屏渲染的Render接口的Callback行为：如果为true，则Callback为异步Post，如果为false，为同步Post
/// 默认为false
@property (nonatomic) BOOL asyncThread;

/// (一次 init，一次 render)  renderOnce 设置为true
/// (一次 init，多次 render)  renderOnce 设置为false
/// 默认值是false.
@property (nonatomic) BOOL renderOnce;

/// 输出尺寸
@property (nonatomic) int width;

/// 输出的宽
@property (nonatomic) int height;

// Just like INSWatermark info you set for INSOffscreenRender
@property (nonatomic, nullable) INSExporter2WatermarkInfo *waterMarkInfo;

@end


@interface INSOffscreenRenderSession : NSObject<INSRenderSession>

@property (nonatomic, readonly) INSOffscreenRenderSessionConfig *sessionConfig;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithSessionConfig:(INSOffscreenRenderSessionConfig *)sessionConfig;

/// 如果是asyncThread 为false， 则completion为同步接口；否则为异步接口
- (void)render:(INSSampleGroup *)sampleGroup completion:( void (^)(INSMediaSample * _Nullable mediaSample, NSError * _Nullable error))completion;

/*
@property (nonatomic, readonly) INSRenderSessionRequest *request;

@property (nonatomic, readonly) INSOffscreenMediaInput *mediaInput;

@property (nonatomic, readonly) INSOffscreenRenderOutput *renderOutput;

- (instancetype)initWithRequest:(INSRenderSessionRequest *)request mediaInput:(INSOffscreenMediaInput *)mediaInput renderOutput:(INSOffscreenRenderOutput *)renderOutput;
*/

@end

NS_ASSUME_NONNULL_END
