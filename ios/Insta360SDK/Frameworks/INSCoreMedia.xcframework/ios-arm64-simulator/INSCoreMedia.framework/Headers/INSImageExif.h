//
//  INSImageExif.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/10/26.
//  Copyright © 2017年 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSMediaGps;

@interface INSImageExif : NSObject

- (instancetype) initDefaultWithWidth:(NSInteger)width height:(NSInteger)height cameraType:(NSString*_Nullable)cameraType;

@property (nonatomic, copy, nullable) NSString *make;
@property (nonatomic, copy, nullable) NSString *model;
@property (nonatomic, strong, nullable) NSNumber *orientation;                //unsigned short
@property (nonatomic, strong, nullable) NSNumber *xResolution_fir;            //int
@property (nonatomic, strong, nullable) NSNumber *xResolution_sec;            //int
@property (nonatomic, strong, nullable) NSNumber *yResolution_fir;            //int
@property (nonatomic, strong, nullable) NSNumber *yResolution_sec;            //int
@property (nonatomic, strong, nullable) NSNumber *resolutionUnit;

@property (nonatomic, strong, nullable) NSNumber *exposureTime;
@property (nonatomic, strong, nullable) NSNumber *exposureTime_fir; // Rational
@property (nonatomic, strong, nullable) NSNumber *exposureTime_sec; // Rational
//unsigned short
@property (nonatomic, copy, nullable) NSString *software;

@property (nonatomic, strong, nullable) NSNumber *pixelXDimension;            //int
@property (nonatomic, strong, nullable) NSNumber *pixelYDimension;            //int
@property (nonatomic, copy, nullable) NSString *copyright;
@property (nonatomic, strong, nullable) INSMediaGps *gps;
@property (nonatomic, copy, nullable) NSString *dateTimeOriginal;
@property (nonatomic, copy, nullable) NSString *dateTimeDigitized;

@property (nonatomic, strong, nullable) NSNumber *iSOSpeed; // long
@property (nonatomic, strong, nullable) NSNumber *whiteBalance; // Short

@property (nonatomic, strong, nullable) NSNumber *exposureBiasValue_fir; // SRational
@property (nonatomic, strong, nullable) NSNumber *exposureBiasValue_sec; // SRational

@property (nonatomic, strong, nullable) NSNumber *apertureValue_fir; // Rational
@property (nonatomic, strong, nullable) NSNumber *apertureValue_sec; // Rational

@property (nonatomic, strong, nullable) NSNumber *fNumber_fir; // Rational
@property (nonatomic, strong, nullable) NSNumber *fNumber_sec; // Rational

@property (nonatomic, strong, nullable) NSNumber *shutterSpeedValue_fir; // SRational
@property (nonatomic, strong, nullable) NSNumber *shutterSpeedValue_sec; // SRational

@property (nonatomic, strong, nullable) NSNumber *focalLength_fir; // Rational
@property (nonatomic, strong, nullable) NSNumber *focalLength_sec; // Rational
@property (nonatomic, copy, nullable) NSString *fileSource;//default is nil

@end

NS_ASSUME_NONNULL_END

