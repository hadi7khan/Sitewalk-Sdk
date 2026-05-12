//
//  INSFrameTimePicker.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/11/23.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM (NSInteger, INSFrameTimePickerErrorCode) {
    INSFrameTimePickerErrorCodeInvalidParam = -1001,
    INSFrameTimePickerErrorCodeFcpError     = -1002,
};

@class INSTimeScale;
@class INSEmSegment;
@class INSIdxTimed;
@interface INSFrameTimePicker : NSObject

/// 初始化对象
-(instancetype)init NS_UNAVAILABLE;

/// @discussion 建议都使用initWithPath.
/// @param path 普通视频地址、循环录影视频json字符串、循环录影视频json文件地址
-(instancetype)initWithPath:(NSString *)path;

/// @discussion 如果调用者首次通过initWithPath的方法，获取到getRawFrameTimeList之后，后续流程可以直接用这个list加载，这样可以避免开启一次解码。
/// 注意，仍然需要执行open
-(instancetype)initWithRawFrameTimeList:(NSArray<INSIdxTimed *> *)rawFrameTimeList;

/// @discussion 接口有局限性，只支持视频地址.
/// @param url 文件URL
-(instancetype)initWithURL:(NSURL*)url DEPRECATED_MSG_ATTRIBUTE("Please use initWithPath");

/// @discussion 接口有局限性，**建议也使用initWithPath**，可以使用INSEmSegmentUtils把INSEmSegment转换为json字符串传入，来实现接口的统一。
-(instancetype)initWithEmSegments:(NSArray<INSEmSegment*>*)emSegments DEPRECATED_MSG_ATTRIBUTE("Please use initWithPath");


/// 在init方法之后，必须调用，成功返回nil，错误返回error
-(NSError* _Nullable)open;

/// 获取所有原始时间戳
/// 所谓原始时间错指的是，不添加调速、trim信息，该视频的所有原始时间戳
-(NSArray<INSIdxTimed*>*)getRawFrameTimeList;

/// @param startTime 起始时间
/// @param endTime 结束时间
-(NSArray<INSIdxTimed *> *)getPreviewSegmentIdxTimeWithStartTimeMs:(double)startTime
                                                         endTimeMs:(double)endTime
                                                totalSrcDurationMs:(double)totalSrcDurationMs
                                                         framerate:(double)frameRate
                                                        timeScales:(NSArray<INSTimeScale*>* _Nullable)timeScales;

-(NSArray<INSIdxTimed *> *)getExporterSegmentIdxTimeWithStartTimeMs:(double)startTimeMs
                                            endTimeMs:(double)endTimeMs
                                   totalSrcDurationMs:(double)totalSrcDurationMs
                                            framerate:(double)frameRate
                                        realFramerate:(double)realFrameRate
                                      exportOutputFps:(double)exportOutputFps
                                           timeScales:(NSArray<INSTimeScale *>* _Nullable)timeScales
                                   keepMotionBlurTime:(BOOL)keepMotionBlurTime;

/// @param path /// 以字符串的init方法为主，依照底层接口形式，path支持三种形态：
/// 1. 视频文件的地址
/// 2. 循环录影文件的emu json文件地址
/// 3. 循环录影文件的emu json 字符串
+(NSArray<INSIdxTimed *> *)getPreviewSegmentIdxTimeWithWithPath:(NSString *)path
                                                    startTimeMs:(double)startTime
                                                      endTimeMs:(double)endTime
                                             totalSrcDurationMs:(double)totalSrcDurationMs
                                                      framerate:(double)frameRate
                                                     timeScales:(NSArray<INSTimeScale*>* _Nullable)timeScales;


/// @discussion If you want a timelist of clipSrcTime with double format, you can use INSIdxTimed.clipSrcTimeMs
+(NSArray<INSIdxTimed *> *)getExporter2SegmentIdxTimeWithPath:(NSString *)path
                                          startTimeMs:(double)startTimeMs
                                            endTimeMs:(double)endTimeMs
                                   totalSrcDurationMs:(double)totalSrcDurationMs
                                            framerate:(double)frameRate
                                        realFramerate:(double)realFrameRate
                                      exportOutputFps:(double)exportOutputFps
                                           timeScales:(NSArray<INSTimeScale *>* _Nullable)timeScales
                                   keepMotionBlurTime:(BOOL)keepMotionBlurTime;

/// 用于Story页面添加图片导出，图片导出不涉及变速，fps固定
/// @param startTimeMs 导出起始时间
/// @param endTimeMs 导出结束时间
/// @param endTimeMs 导出结束时间
/// @param frameRate 导出帧率
+(NSArray<INSIdxTimed *> *)getImageExportIdxTimeWithStartTimeMs:(double)startTimeMs
                                                      endTimeMs:(double)endTimeMs
                                             totalSrcDurationMs:(double)totalSrcDurationMs
                                                      framerate:(double)frameRate;

/**
 * @param clipsFps all the clip fps
 * 1 fps is double type, same as param of ExporterFileClip2 [fps]
 * 2 image clip -- > set fps 0
 * @param exportFps
 * exactly match fps that choose by user in UI
 * eg: 24/30/50/60/..
 * @param isProject reserved
 * same as isProject in construct {@link ExportInfo2}
 * true: more than clip export one video
 * false: single clip export one video exclude in video preview UI
 * @return real export fps
 */
+(double)getExactExportFps:(NSArray<NSNumber *>* _Nullable)clipsFps exportFps:(int)exportFps isProject:(BOOL)isProject;


@end

NS_ASSUME_NONNULL_END
