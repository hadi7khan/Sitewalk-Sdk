//
//  INSDetector.h
//  INSCoreMedia
//
//  Created by moonstar on 2024/11/12.
//  Copyright © 2024 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

///# detector配置 | 是否需要支持设置每种检测器的阈值?
@interface INSDetectorConfig : NSObject

@property (nonatomic,copy) NSString * detectModelPath;

@property (nonatomic,copy,nullable) NSString * debugPath;

@property (nonatomic) BOOL debugFlag;
 
@property (nonatomic) CGFloat scoreThr;

- (instancetype)init:(NSString*)detectModelPath debugPath : (NSString *)debugPath debugFlag:(BOOL)debugFlag scoreThr:(CGFloat)scoreThr;

@end

///# detector结果返回  同旧版本
@interface INSDetectorRecognition : NSObject

@property (nonatomic ,readonly, copy) NSString *name;

@property (nonatomic ,readonly) CGFloat confidence;

@property (nonatomic ,readonly) CGRect box;

@end


///# detector 新的识别器 2024/11/12

@interface INSDetector : NSObject

- (instancetype)init NS_UNAVAILABLE;

- (nullable instancetype)initDetectorConfig : (INSDetectorConfig*) detectConfig;

/// @brief detectWithUIImage|detectWithCVPixelBuffer 识别一张图片，如果数组中没有元素，表示没有识别到物体
/// @param image|pixelBuffer 输入图片
/// @param renderScale 一个比例，因为识别结果是相对于图片本身尺寸的，如果这个位置不满足你的需求，可以通过配置renderScale来调整INSROIRecognition Box. 如果图片本身尺寸(750, 750)，且该值配置为2，那么得到的box尺寸为(375, 375) 。0为非法值，会被处理为默认值1。
- (NSArray<INSDetectorRecognition *> *)detectWithUIImage:(UIImage *)image renderScale:(CGFloat)renderScale;

- (NSArray<INSDetectorRecognition *> *)detectWithCVPixelBuffer:(CVPixelBufferRef)pixelBuffer renderScale:(CGFloat)renderScale;


/// @brief adjustWithUIImage|adjustWithCVPixelBuffer 物体movetocenter 之后 我们需要继续识别中心物体的坐标给追踪
/// @param image|pixelBuffer 输入图片
/// @param renderScale 同上
/// @param recognition 待调整的待追踪物体的位置 movetocenter 之前的
- (INSDetectorRecognition*) adjustWithUIImage:(UIImage *)image renderScale:(CGFloat)renderScale recognition :(INSDetectorRecognition*)recognition;

- (INSDetectorRecognition*) adjustWithCVPixelBuffer:(CVPixelBufferRef)pixelBuffer renderScale:(CGFloat)renderScale recognition :(INSDetectorRecognition*)recognition;



@end





NS_ASSUME_NONNULL_END
