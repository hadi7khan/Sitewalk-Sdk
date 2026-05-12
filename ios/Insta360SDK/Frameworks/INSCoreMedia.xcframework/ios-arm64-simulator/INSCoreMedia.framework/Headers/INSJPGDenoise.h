//
//  INSJPGDenoise.h
//  INSCoreMedia
//
//  Created by HFY on 2020/12/30.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSJPGDenoiseImageSensorType) {
    // 普通图片（包含截图）
    INSJPGDenoiseImageSensorTypeUnknown = 0,
    // 577
    INSJPGDenoiseImageSensorTypeIMX577 = 1,
    // 283
    INSJPGDenoiseImageSensorTypeIMX283 = 2,
    // 586
    INSJPGDenoiseImageSensorTypeIMX586 = 3,
};

typedef NS_ENUM(NSUInteger, INSJPGDenoiseErrorCode) {
    INSJPGDenoiseErrorCodeParamInvalid = 0,
    INSJPGDenoiseErrorCodeDenoiseFailed = 1,
    INSJPGDenoiseErrorCodeImageData = 2,
    INSJPGDenoiseErrorCodeOpenCV = 3,
};

@interface INSJPGDenoise : NSObject

@property (nonatomic, readonly)INSJPGDenoiseImageSensorType imageType;

- (instancetype)initWithImageType:(INSJPGDenoiseImageSensorType)imageType;

- (nullable NSData *)denoiseWithImage:(NSData *)image
                                iso:(int)iso
                                PackagedModelInfo:(NSArray<INSModelIDPath*>*)PackagedModelInfo
                                error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END
