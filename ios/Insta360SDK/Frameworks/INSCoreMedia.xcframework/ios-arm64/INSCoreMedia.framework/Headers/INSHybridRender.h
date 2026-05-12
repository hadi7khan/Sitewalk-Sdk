//
//  INSHybridRender.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/9.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSRenderModel;
@class INSSampleGroup;
@protocol INSRenderModelConfig;

@interface INSHybridRender : NSObject

@property (nonatomic, strong, nullable) INSRenderModel *renderModel;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithRenderModel:(INSRenderModel *)renderModel;

- (void)start;
- (void)pause;

- (CGSize)displaySize;

- (BOOL)needUpdate;

- (void)enableFpsLogger:(BOOL)enable;

/// 截图
/// @param completion 如果截图成功，在底层特殊线程执行回调，否则，在调用线程执行回调，且image = nil
- (void)snapshotCompletion:(void(^)(UIImage *__nullable image))completion;
- (void)snapshotWidth:(int)imageWidth imageHeight:(int)imageHeight completion:(void(^)(UIImage *__nullable image))completion;

// 动态设置render model
- (void)setRootRenderModel:(INSRenderModel*)rootRenderModel;

@end

NS_ASSUME_NONNULL_END
