//
//  INSMetalNativeFilter.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/10/20.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreVideo/CoreVideo.h>
#import "INSMetalFilter.h"

NS_ASSUME_NONNULL_BEGIN
@protocol INSMetalNativeFilterAdaptor <NSObject>

/// CoreMedia开发者可以自行实现这个方法
/// bmg目前的机制：
/// 1. inputBuffer是纹理单元上拷贝下来的，仅用来提供给上层作为输入的图像
/// 2. outputBuffer绑定了内部纹理ID的，为加了滤镜后的显示效果。需要通过GPU的操作来修改他才能生效。
/// 如果使用输入帧，即不添加任何滤镜，则返回false, bmg来处理这种情况
- (BOOL)onDraw:(CVPixelBufferRef)inputBuffer outputBuffer:(CVPixelBufferRef)outputBuffer timestamp:(double)timestamp;

@end



typedef NS_ENUM(NSUInteger, INSMetalNativeFilterBufferCopyMode) {
    
    INSMetalNativeFilterBufferCopyModeNone = 0,
    /*
     * Use Blit copy texture. NOTE: this will cause CPU halt untill GPU complete commandQueue, this is a synchronizate mode
     */
    INSMetalNativeFilterBufferCopyModeDirectly = 1,
    /*
     * Use double buffer to cache two texture, one is previous frame texture and one is current frame texture,
     * for rendering, we use previous texture to processing HDR_net and the result
     */
    INSMetalNativeFilterBufferCopyModeDoubleBuffer = 2,
    
};


/**
 * @brief 使用裸的 OpenGL/Metal API 或者第三方 渲染 库进行处理的 filter 基类。
 * INSCoreMeida的开发者，在其派生类中，必须实现INSMetalNativeFilterAdaptor协议中定义的方法，来“截获”bmg对当前纹理的处理。
 * 在你实现的派生类中，通过INSMetalNativeFilterAdaptor 提供的方法获取纹理信息后，后续可以有两种处理模式可选：
 * 1. 用原生渲染API进行处理，实现自定义的滤镜；（作为上层开发者，你也可以这么来实现自己的滤镜）
 * 2. 通过INSMetalNativeFilterListener，把纹理信息抛出，上层自行处理；
 *
 * **注意** ：无论任何情况，都需要保证你对纹理的处理线程，始终为渲染线程
 */

@interface INSMetalNativeFilterBase : INSMetalFilter <INSMetalNativeFilterAdaptor>

@property (nonatomic, readonly)INSMetalNativeFilterBufferCopyMode copyMode;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithName:(NSString *)name bufferCopyMode:(INSMetalNativeFilterBufferCopyMode)copyMode;

@end

NS_ASSUME_NONNULL_END
