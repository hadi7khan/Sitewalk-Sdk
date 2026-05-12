//
//  INSMetalOffscreenRender.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/12.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@class INSSampleGroup;
@class INSRenderModel;
@protocol INSRenderModelUpdate;
@protocol INSDisplayDelegate;

@interface INSMetalOffscreenRender : NSObject<INSDisplayDelegate>

@property(nonatomic, readonly) int width;

@property(nonatomic, readonly) int height;

@property(nonatomic, readonly) INSRenderModel *renderModel;

-(instancetype)initWithRenderModel:(INSRenderModel *)model width:(int)width height:(int)height;

-(void) setSampleGroup:(INSSampleGroup*)sampleGroup;

/// PixelBuffer交由外部管理，使用者记得释放
-(nullable CVPixelBufferRef)renderToPixelBuffer;

/// renderToPixelBuffer + PixelBufferToUIImage两部分组成，其中PixelBufferToUIImage拷贝了内存块到UIImage中，无需担心野指针，速度慢
-(nullable UIImage *)renderToUIImage;

/// renderToPixelBuffer + PixelBufferToNSData, 其中PixelBufferToNSData拷贝了内存到NSData中，无需担心野指针，速度和renderToUIImage相当
-(nullable NSData *)renderToJpegData;

/// renderToPixelBuffer + PixelBufferToUIImage，但是PixelBufferToUIImage仅仅是使用了内存的引用，如果render释放后，外部依然访问该返回值，则会导致野指针
-(nullable UIImage *)renderToUIImageMoveRef;

@property (nonatomic, weak) id<INSRenderModelUpdate> renderModelConfigDelegate;

@end

NS_ASSUME_NONNULL_END
