//
//  INSImageDecoder.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/7.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSSampleGroup;
@class INSMediaSample;

typedef NS_ENUM (NSUInteger, INSImageDecoderOutputFormat) {
    INSImageDecoderOutputFormatRGBA = 0,
    INSImageDecoderOutputFormatYUV,
};
@interface INSImageDecoderOption : NSObject

/// 默认解出来是RGBA
@property(nonatomic) INSImageDecoderOutputFormat outputFormat;

@end

@interface INSImageDecoder : NSObject

- (nullable INSSampleGroup *)decodeWithData:(NSData *)data option:(INSImageDecoderOption  * _Nullable)option error:(NSError * _Nullable * _Nullable)error;
- (nullable INSSampleGroup *)decodeWithURL:(NSURL *)url option:(INSImageDecoderOption  * _Nullable)option error:(NSError * _Nullable * _Nullable)error;

/// @param data2 5.7k 第二路
- (nullable INSSampleGroup *)decodeWithData:(NSData *)data data2:(NSData * _Nullable)data2 option:(INSImageDecoderOption  * _Nullable)option error:(NSError * _Nullable * _Nullable)error;



@end

NS_ASSUME_NONNULL_END
