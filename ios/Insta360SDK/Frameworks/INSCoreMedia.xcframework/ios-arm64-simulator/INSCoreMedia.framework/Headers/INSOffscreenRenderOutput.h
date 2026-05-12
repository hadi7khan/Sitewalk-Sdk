//
//  INSOffscreenRenderOutput.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/7/11.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSSampleData;
@class INSOffscreenRenderOutput;
@protocol INSOffscreenRenderOutputDelegate <NSObject>

- (void)renderOutput:(INSOffscreenRenderOutput *)renderOutput didRender:(INSSampleData * _Nullable)sampleData error:(NSError * _Nullable)error;

@end

@interface INSOffscreenRenderOutput : NSObject

@property (nonatomic, readonly) int width;

@property (nonatomic, readonly) int height;

@property (nonatomic, readonly, weak) id<INSOffscreenRenderOutputDelegate> delegate;

- (instancetype)initWithWidth:(int)width height:(int)height delegate:(id<INSOffscreenRenderOutputDelegate>)delegate;

@end

NS_ASSUME_NONNULL_END
