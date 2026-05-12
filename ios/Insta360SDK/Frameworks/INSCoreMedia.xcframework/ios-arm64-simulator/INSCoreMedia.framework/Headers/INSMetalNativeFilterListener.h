//
//  INSMetalNativeFilterListener.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/10/20.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreVideo/CoreVideo.h>

NS_ASSUME_NONNULL_BEGIN

@protocol INSMetalNativeFilterListener <NSObject>

- (BOOL)onDraw:(CVPixelBufferRef)inBuffer outBuffer:(CVPixelBufferRef)outBuffer;

@end

NS_ASSUME_NONNULL_END
