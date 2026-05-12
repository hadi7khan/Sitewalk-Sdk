//
//  INSProtectorClassify.h
//  INSCoreMedia
//
//  Created by insta360 on 2024/9/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSProtectorClassify_h
#define INSProtectorClassify_h
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSPlayerImage.h"

typedef NS_ENUM(NSInteger, INSCameraName) {
    INSCameraNameOneR = 0,
    INSCameraNameOneRS = 1,
    INSCameraNameSphere = 2,
    INSCameraNameDrone = 3,
    INSCameraNamePC = 4,
    INSCameraNameOne = 5,
    INSCameraNameOneX = 6,
    INSCameraNameOneX2 = 7,
    INSCameraNameOneX3 = 8,
    INSCameraNameOneX4 = 9,
};

typedef NS_OPTIONS(NSUInteger, INSOffsetConvertOptions) {
    INSOffsetConvertOptionNone                   = 0,
    INSOffsetConvertOptionEnableWaterProof       = 1 << 0, // ONE X 保护镜
    INSOffsetConvertOptionEnableDivingAir        = 1 << 1, // 潜水壳（水上）
    INSOffsetConvertOptionEnableDivingWater      = 1 << 2, // 潜水壳（水下）
    INSOffsetConvertOptionEnableDivingAirV2      = 1 << 3, // 新版潜水壳（水上）
    INSOffsetConvertOptionEnableDivingWaterV2    = 1 << 4, // 新版潜水壳（水下）
    INSOffsetConvertOptionEnableBuckleShell      = 1 << 5, // 卡扣式弧面镜
    INSOffsetConvertOptionEnableAdhesiveShell    = 1 << 6, // 黏贴式球面镜
    INSOffsetConvertOptionEnableGlassShell       = 1 << 7, // 玻璃保护镜(S)
    INSOffsetConvertOptionEnablePlasticCement    = 1 << 8, // 塑胶保护镜(A)
    INSOffsetConvertOptionEnableAverageShell     = 1 << 9,  // A/S平均
    INSOffsetConvertOptionEnableNDFilter         = 1 << 10, // ND镜
    INSOffsetConvertOptionEnableDivingWaterPro   = 1 << 11, // Pro版潜水壳（水下）
    INSOffsetConvertOptionEnableDivingAirPro     = 1 << 12, // Pro版潜水壳（水上）
};

typedef NS_ENUM(NSInteger, INSDetectType) {
    INSDetectBestOffset =0,
    INSDetectUnderWater = 1,
};
 
@interface INSProtectorClassify : NSObject

// @brief: convert correct offset for render
// @param cameraName: such as : "Insta360 X4"
// @param offset: offset input
// @param options: shell protector options
+(NSString*_Nullable)resolveOffsetShell:(NSString*_Nonnull)cameraName
                                 offset:(NSString*_Nonnull)offset
                                options:(INSOffsetConvertOptions)options;

// @brief: detect best offset using by shell data, implementation
+(NSString* _Nullable)detectBestOffsetWithDataImpl:(NSData* _Nonnull)shellData
                                    cameraName:(NSString*_Nonnull)cameraName
                                    cropOffset:(NSString* _Nonnull)cropOffset
                                    detectType: (INSDetectType)detectType
                                    args: (NSArray<id>* _Nullable)args;

// @brief: identify the best offset using by UI Image
// @param images: Read through system interface IO
+(NSString* _Nullable)detectBestOffsetWithUIImagesImpl:(NSArray<UIImage *> *_Nonnull)images
                                        cameraName:(NSString*_Nonnull)cameraName
                                        cropOffset:(NSString* _Nonnull)cropOffset
                                        detectType: (INSDetectType)detectType
                                        args: (NSArray<id>* _Nullable)args;

// @brief: identify the best offset using by UI Image
// @param urls: all video url
+(NSString* _Nullable)detectBestOffsetWithUrlsImpl:(NSArray<NSURL*>*_Nonnull)urls
                                            cameraName:(NSString*_Nonnull)cameraName
                                            cropOffset:(NSString* _Nonnull)cropOffset
                                            detectType: (INSDetectType)detectType
                                            args: (NSArray<id>* _Nullable)args;
// @brief: identify the best offset using by shell data
// @param cameraName: obtain through videoasset tool
// @param cropOffset: The input offset is used for conversion, but offset must crop to be bareCuttingOffset
// @param modelPaths: input paths of SVM classification model
// @param shellData: store binary image data
// @param  hasVerticalBattery: default parameters is false
+(NSString* _Nullable)detectBestOffsetWithData:(NSData* _Nonnull)shellData
                                    cameraName:(NSString*_Nonnull)cameraName
                                    cropOffset:(NSString* _Nonnull)cropOffset
                            hasVerticalBattery:(BOOL)hasVerticalBattery;

// @brief: identify the best offset using by playerImages
// @param playerImages: Recognition requires three frames by Frame extractor
+(NSString* _Nullable)detectBestOffsetWithPlayerImages:(NSArray<INSPlayerImage *> *_Nonnull)playerImages
                                            cameraName:(NSString*_Nonnull)cameraName
                                            cropOffset:(NSString* _Nonnull)cropOffset
                                    hasVerticalBattery:(BOOL)hasVerticalBattery;

// @brief: identify the best offset using by UI Image
// @param images: Read through system interface IO
+(NSString* _Nullable)detectBestOffsetWithUIImages:(NSArray<UIImage *> *_Nonnull)images
                                        cameraName:(NSString*_Nonnull)cameraName
                                        cropOffset:(NSString* _Nonnull)cropOffset
                                hasVerticalBattery:(BOOL)hasVerticalBattery;

// @brief: identify the best offset using by UI Image
// @param urls: all video url
+(NSString* _Nullable)detectBestOffsetWithUrls:(NSArray<NSURL*>*_Nonnull)urls
                                    cameraName:(NSString*_Nonnull)cameraName
                                    cropOffset:(NSString* _Nonnull)cropOffset
                            hasVerticalBattery:(BOOL)hasVerticalBattery;

// @brief: Identify whether it is uner water
+(NSString* _Nullable)detectDivingUnderWaterWithData: (NSData* _Nonnull)shellData
                                          cameraName:(NSString* _Nonnull)cameraName
                                          cropOffset:(NSString* _Nonnull)cropOffset;

//@brief: Identify whether it is uner water
+(NSString* _Nullable)detectDivingUnderWaterWithUIImages:(NSArray<UIImage *> *_Nonnull)images
                                            cameraName:(NSString*_Nonnull)cameraName
                                            cropOffset:(NSString* _Nonnull)cropOffset;

// @brief: Identify whether it is uner water
+(NSString* _Nullable)detectDivingUnderWaterWithUrls:(NSArray<NSURL*>*_Nonnull)urls
                                        cameraName:(NSString*_Nonnull)cameraName
                                        cropOffset:(NSString* _Nonnull)cropOffset;
// @brief: Identify whether it has been installed heat shell
// @param cameraName: obtain through videoasset tool
// @param cropOffset: The input offset is used for conversion, but offset must crop to be bareCuttingOffset
// @param modelPath57K: 5.7K model
// @param modelPath8K: 8K model
// @param shellData: store binary image data
// @param  is8K: Is the resolution 8K?  default parameters is false
+(BOOL)detectHeat:(NSString*_Nonnull)cameraName
       cropOffset:(NSString* _Nonnull)cropOffset
        shellData:(NSData* _Nonnull)shellData
             is8K:(BOOL)is8K;

+(BOOL)detectHeat:(NSString*_Nonnull)cameraName
       cropOffset:(NSString* _Nonnull)cropOffset
           images:(NSArray<UIImage *> *)images
             is8K:(BOOL)is8K;


// @brief: obtain options by offset
+(INSOffsetConvertOptions)ConvertOffsetToOptions:(NSString*_Nonnull)offset;

+(INSOffsetConvertOptions)GetOptionsFromOffset:(NSString*_Nonnull)offset;

@end

#endif /* INSProtectorClassify_h */
