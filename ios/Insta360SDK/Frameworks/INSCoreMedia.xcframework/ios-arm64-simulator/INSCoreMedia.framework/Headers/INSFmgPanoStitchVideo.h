//
//  INSFmgPanoStitch.h
//  INSCoreMedia
//
//  Created by dml on 2022/10/31.
//  Copyright © 2022 insta360. All rights reserved.
//

#ifndef INSFmgPanoStitchVideo_h
#define INSFmgPanoStitchVideo_h

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"

#import "INSFmgPanoStitch.h"
//UNKNOWN = -1,
//RGB24 = 1,
//BGR24,
//BGRA32,
//RGBA32,
//YUV444,
//YUV420, // yyyyyyyyuuvv
//YV12,   // yyyyyyyyvvuu
//NV12,   // yyyyyyyyuvuv
//NV21,   // yyyyyyyyvuvu
//GRAY,

//typedef NS_ENUM(NSInteger, INSFmgPanoStitchType)

typedef NS_ENUM(NSInteger, INSFmgInputImageType){
    INSFmgInputImageTypeRGBA = 0,
    INSFmgInputImageTypeNV12 = 1,
};

typedef NS_ENUM(NSInteger, INSImageType);


@interface INSFmgPanoStitchVideoInfo : NSObject

@property (nonatomic, copy) NSString *outputPath;

@property (nonatomic) int width;
@property (nonatomic) int height;
@property (nonatomic) INSFmgInputImageType inputImageType;

@property (nonatomic) double scale;
@property (nonatomic) double fmgFov;
@property (nonatomic) double projectionDistance;

@property (nonatomic) BOOL wideAngle;
@property (nonatomic) BOOL refineRotation;
@property (nonatomic) BOOL stitchRaw;

@property (nonatomic) BOOL reduceMemory;

@property (nonatomic) INSFmgPanoStitchType stitchType;
@property (nonatomic) INSFmgPanoStitchMode stitchMode;

@property (nonatomic) BOOL isDebug;
@property (nonatomic, copy) NSString* debugPath;
// 当前线上是启用的，这有可能导致 Finish 失败返回 -1。如果要禁用，使无论如何都返回成片，则设置 false
@property (nonatomic) BOOL isCheckValidArea;

//AI padding
@property (nonatomic) BOOL isRelease;
@property (nonatomic) BOOL isOpenAiPadding;
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;

// 进度回调
@property (nonatomic) void(^fmgProcessCallBack)(float rate);

@end


@interface INSFmgPanoStitchVideo : NSObject

-(nullable NSError*)loadInfo:(INSFmgPanoStitchVideoInfo*)info;

-(BOOL)validImageWidthIndex:(int)index x:(double)x y:(double)y z:(double)z w:(double)w;

/***
 * 返回 -20继续送图
 * 返回 0 结束分析
 * 其它结果都是分析出错
 */
-(nullable NSError*)processImage:(CVPixelBufferRef)image;

-(nullable NSError*)Finish;

/**
 * 中断过程，避免第二轮送图和blend过程耗时。建议之后new一个新的使用
 */
-(void)Cancel;

/**
 * 对拼接出的图像做调色处理
 * sharpness表示锐度（参数取值范围为 0.0 到 1.0， 默认为0.0。值越大，锐度越高。），contrast表示对比度（参数的默认范围是 0.0 到 4.0。值为 1.0 表示没有变化，值越大对比度越高。）
 **/

- (UIImage *)adjustSharpnessAndContrastOfImage:(UIImage *)image sharpness:(CGFloat)sharpness contrast:(CGFloat)contrast;


- (BOOL)RgbaToNV12PixelBuffer:(CVPixelBufferRef)pixelBufferRGBA pixelBufferYUV:(CVPixelBufferRef)pixelBufferNV12;

// 测试接口
-(void)Test;

@end



#endif /* INSFmgPanoStitch_h */
