//
//  INSSampleData.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/7/11.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 作为SDK对外部推帧
@class INSMediaSampleMeta;
@interface INSSampleData : NSObject

- (instancetype)init NS_UNAVAILABLE;

- (INSMediaSampleMeta *)meta;

- (nullable NSData *)data;

- (nullable UIImage *)image;

- (nullable CVPixelBufferRef)pixelBuffer;

@end

NS_ASSUME_NONNULL_END
