//
//  INSTrackerOnline.h
//  INSCoreMedia
//
//  Created by insta360 on 2022/8/30.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSFMGTrackerConfiguration.h"
#import "INSSceneModelMap.h"


NS_ASSUME_NONNULL_BEGIN

@class INSFMGTrackerConfiguration;
@interface INSFMGTrackerOnline : NSObject

/// 如果是INSFMGTrackerTargetFlagCustom类型追踪 必须赋值 待追踪物体的框位置

@property (nonatomic, readonly) CGRect roiRect;

@property (nonatomic, readonly) INSFMGTrackerConfiguration *configuration;

- (instancetype)init NS_UNAVAILABLE;

- (nullable instancetype) initWithTestURL:(NSURL*) URL Cache:(NSString *)cacheImageDir;

- (void) FMGFeatureTestUrl : (NSURL*) videoURL dstVideoURL:(NSURL*) dstVideoURL;

/// 设置模型的根路径和配置文件的路径 如果没有设置 或者是设置的路径有问题 会导致整个追踪异常
/// @param modelDir FMG模型的根路径，路径最后无反斜杠 / 设置模型的根路径和配置文件的全路径
/// @note 2024/4/19 之后 绑定在内部的 json 配置文件和 FMG 模型包解绑 原有的不变
+ (void) setModelAndCfgPath:(NSString *) modelDir;


/// @return -2015 - 预加载错误
///         -2016 - 取消预加载
///             0 - 完成预加载
+ (NSError*_Nullable) preload;
/// @brief 置位函数，应在需要中止预加载时置true ｜ 预加载开始时置false ｜ 预加载结束时置true（以保证完成预加载后下次进入拍摄页不需要第二次预加载）
/// @note 不保证线程安全
/// @param flag  true - 中止预加载 | false - 不中止预加载
+ (void) preloadStop:(BOOL) flag;


///@brief 提前加载单例 防止后面首次使用卡顿 注意需要传入正确的路径 the same as setModelAndCfgPath:
+ (void) preloadSelector:(NSString *) modelDir;


- (instancetype) initWithConfiguration:(INSFMGTrackerConfiguration*) configuration ROI:(CGRect) roiRectl;


- (INSFMGTrackerOnlineResult* )DetectInit:(CVPixelBufferRef)pixelBuffer;

/// -- 录屏追踪模式 需要严格按照30fps进行调用
- (INSFMGTrackerOnlineResult*) FMGTrack:(CVPixelBufferRef)pixelBuffer;


///@brief changeMultiTrackLead multitracker change lead
///@note you need make sure change frame euqul current input frame
///@param pixelBuffer current frame
///@param newLeadRect lead rect that give you 
///@return Only attention {.resultState} is success/other
- (INSFMGTrackerOnlineResult*) changeMultiTrackLead:(CVPixelBufferRef)pixelBuffer newLeadRect:(CGRect) newLeadRect;

/// @brief 长焦追踪
/// @note tele-tracker not support multi-person
/// @param srcPixelBuffer 主摄帧
/// @param dstPixelBuffer 长焦帧
/// @param camera_ratio 几倍焦
- (INSFMGTrackerOnlineResult*) FMGTrack:(CVPixelBufferRef)srcPixelBuffer dstPixelBuffer:(CVPixelBufferRef)dstPixelBuffer camera_ratio:(float)camera_ratio;

/// @brief 长焦追踪
/// @note tele-tracker not support multi-person
/// @param srcPixelBuffer 主摄帧
/// @param dstPixelBuffer 长焦帧
/// @param camera_ratio 几倍焦
/// @param scaleRatio 广角需要放大的倍数，如x2、x3等
- (INSFMGTrackerOnlineResult*) FMGTrack:(CVPixelBufferRef)srcPixelBuffer
                         dstPixelBuffer:(CVPixelBufferRef)dstPixelBuffer
                           camera_ratio:(float)camera_ratio
                             scaleRatio:(float)scaleRatio;

/// @brief GetCameraAlignmentTele2Wide 长焦框换算到主摄框
/// @param srcPixelBuffer 主摄帧
/// @param dstPixelBuffer 长焦帧
/// @param camera_ratio 几倍焦
/// @param scaleRatio 广角放大比例，注意这个值会影响camera_ratio值，app传入时需要自行计算好
/// @param srcRect 长焦上的框 (归一化[0-1])
/// @return CGRect 换算到主摄上的帧 (归一化[0-1])
/// @attention 在 App 调用 GetCameraAlignmentTele2Wide 之后内部将追踪框重新设置给底层 不需要 App 再设置
-(CGRect)GetCameraAlignmentTele2Wide:(CVPixelBufferRef)srcPixelBuffer
                      dstPixelBuffer:(CVPixelBufferRef)dstPixelBuffer
                        camera_ratio:(float)camera_ratio
                          scaleRatio:(float)scaleRatio
                             srcRect:(CGRect)srcRect;


/// @brief GetCameraAlignmentTele2Wide 长焦框换算到主摄框
/// @param srcPixelBuffer 主摄帧
/// @param dstPixelBuffer 长焦帧
/// @param camera_ratio 几倍焦
/// @param srcRect 长焦上的框 (归一化[0-1])
/// @return CGRect 换算到主摄上的帧 (归一化[0-1])
/// @attention 在 App 调用 GetCameraAlignmentTele2Wide 之后内部将追踪框重新设置给底层 不需要 App 再设置
-(CGRect)GetCameraAlignmentTele2Wide:(CVPixelBufferRef)srcPixelBuffer dstPixelBuffer:(CVPixelBufferRef)dstPixelBuffer camera_ratio:(float)camera_ratio srcRect:(CGRect)srcRect saveImage:(bool)saveImage;


- (INSFMGTrackerOnlineRecordResult*) GetRecordResult:(bool)isExtremeInversion;

- (CGRect) GetAlogrithmRect;


///@brief SetTrackerZoomRatio 设置追踪帧的zoom 给算法处理突变的场景 ⚠️ 只对人体追踪器生效
///@param trackerZoomRatio 追踪的帧的zoom
- (void) SetTrackerZoomRatio: (float)trackerZoomRatio;

///@brief SetTrackerFilterInit 设置追踪帧的zoom 给app处理突变的场景 ⚠️ 防止显示上的突变
- (void) SetTrackerFilterInit;


- (void)close;

@end
NS_ASSUME_NONNULL_END
