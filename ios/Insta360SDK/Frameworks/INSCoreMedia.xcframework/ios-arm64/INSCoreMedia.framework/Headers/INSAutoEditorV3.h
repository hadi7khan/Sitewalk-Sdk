//
//  Header.h
//  INSCoreMedia
//
//  Created by dml on 2022/11/4.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSExtraEditorData.h"
#import "INSImuSectionGenerator.h"
#import <UIKit/UIKit.h>
#import "INSTimeScale.h"
#import "INSSceneModelMap.h"

#pragma mark - INSAutoEditorV3Info

NS_ASSUME_NONNULL_BEGIN

@class INSOffscreenRender;

typedef NS_ENUM(NSInteger, INSAutoEditorV3MiddleResultType) {
    INSAutoEditorMiddleTypeVideo = 0,
    INSAutoEditorMiddleTypeImage = 1,
};

@interface INSAutoEditorV3Info : NSObject

@property(nonatomic) int width;
@property(nonatomic) int height;
@property(nonatomic) int frameCount;
@property(nonatomic) double fps;

// 将前端设置为处理特殊视频（延时摄影、移动延时、星空延时等）的模式，此模式下的前端将会关闭大部分模块，分析耗时大为减少。注意：调用 Reset 接口之后，前端会被重新设置为处理普通视频的模式。
@property(nonatomic) BOOL isSpecialVideo;

@property(nonatomic) BOOL isTC2Mode; // 是否是间隔录像
@property(nonatomic) BOOL isTC2Prior; // 是否是间隔录像

@property(nonatomic) BOOL isDebug;
@property(nonatomic, nullable, copy) NSString *cacheDir;
//ModelPath
@property(nonatomic, nonnull,copy) NSArray<INSModelIDPath*>* modelIDPathList;
@property(nonatomic, nullable, copy) NSString *videoName;
@property(nonatomic, nullable, copy) NSString *audioPath;

@end


#pragma mark - INSAutoEditorV3TimePair
@interface INSAutoEditorV3TimePair : NSObject

@property(nonatomic) int start;
@property(nonatomic) int end;

@end

@class INSExtraGyroData;
@class INSImuSection;
#pragma mark - INSAutoEditorV3MiddleResult
@interface INSAutoEditorV3MiddleResult : NSObject

@property(nonatomic) INSAutoEditorV3MiddleResultType type;
// trim
@property(nonatomic, nullable) NSArray<INSAutoEditorV3TimePair*>* trimmedSections;

@property(nonatomic) float fps;

// 图片时使用，给Buffer设置标识符，其他两种获取方法不用设置，会有默认值，但图片没有
@property(nonatomic, strong, nullable) NSString *name;

// 仅 序列化/反序列化 时使用
@property(nonatomic, strong, nullable)NSString *filePath;

// IMU精彩片段 序列化使用
@property(nonatomic, strong, nullable)NSString* imuFilePath;

// 是否加密 默认NO
@property(nonatomic)BOOL isEncrypt;

// IMU精彩片段
@property (nonatomic, strong, nullable) NSMutableArray<INSImuSection*>* imuSections;

-(BOOL)serialize;
-(BOOL)deSerialize;

-(BOOL)ImuSerialize;
-(BOOL)ImuDeSerialize;

//序列化IMU精彩片段


@end


#pragma mark - INSAutoEditorV3Result
@interface INSAutoEditorV3Section : NSObject

@property(nonatomic) int start;
@property(nonatomic) int end;

@property(nonatomic) float score;
@property(nonatomic, strong, nullable) NSString *name;
@property(nonatomic, strong, nullable) NSArray<NSString*> *tags;
@property(nonatomic, strong, nullable) NSArray<INSAutoEditorV3TimePair*>* vadSections; // 人声闪避
@property(nonatomic, strong, nonnull) NSArray<INSTimeScale*>* timescales;// 曲线变速
@property(nonatomic, strong, nullable) NSString * speedEffectType; // 调试时使用，提供给测试 fast-slow-fast, fast-in-slow-out, slow-in-fast-out, center-fast, triple-fast, all-fast, all-slow, soundkeys, normal。

@property(nonatomic) INSAutoEditorV3MiddleResultType type;
@property(nonatomic) float imageDuration;

@end

#pragma mark - INSAutoEditorPartialFrontendResult
@interface INSAutoEditorPartialFrontendResult : NSObject

@property(nonatomic) int startFrameIndex;
@property(nonatomic) int startFrameId;

// 仅 序列化/反序列化 时使用
@property(nonatomic, strong, nullable)NSString *filePath;
// 是否加密 默认NO
@property(nonatomic)BOOL isEncrypt;

- (BOOL)serialize;
- (BOOL)deSerialize;

@end

#pragma mark - INSAutoEditorV3
@interface INSAutoEditorV3 : NSObject

@property (nonatomic, readonly) INSOffscreenRender *offscreenRender;

/** 首次加载
 * @param info 初始化信息
 * @return 是否加载成功
 */
-(NSError*)loadeInfo:(INSAutoEditorV3Info*)info modelIDPathList:(NSArray<INSModelIDPath*>*) modelIDPathList;

// 取消load
-(void)cancelLoad;


/** 首次加载
 * @param info 初始化信息
 * @return 是否加载成功
 */
-(nullable NSError*)resetInfo:(INSAutoEditorV3Info*)info;

/** 获取输入帧序号
 * @return 输入帧序号
 */
-(nullable NSArray<NSNumber*>*)getFrameIndex;

/** 解析帧
 * @param pixelBuffer 帧
 * @param index 帧ID
 * @return 是否加载成功
 */
-(nullable NSError*)analyzePixelBuffer:(CVPixelBufferRef)pixelBuffer withIndex:(int)index;


/** 获取中断结果
 * @return 是否成功
 */
-(nullable INSAutoEditorPartialFrontendResult*)getPartialFrontendResultError:(NSError**)error;

/** 加载中断结果
 * @param partialResult 中断信息
 * @return 是否成功
 */
-(nullable NSError*)loadPartialFrontendResult:(INSAutoEditorPartialFrontendResult*)partialResult;

/** 获取中间结果
 * @return 中间结果
 */
-(nullable INSAutoEditorV3MiddleResult*)getMiddleResult;

-(nullable INSAutoEditorV3MiddleResult*)getMiddleResultWithError:(NSError**)resultError;

-(nullable INSAutoEditorV3MiddleResult*)getMiddleResultError:(NSError**)error;

/** 从多个中间结果中获取到最终结果Section
 * @param middleResults 输入中间结果
 * @param timeS 期望时长
 * @param errorList 失败素材列表
 * @return 最终结果
 */
//+(NSArray<INSAutoEditorV3Section*>*)getSectionFromMiddleResults:(NSArray<INSAutoEditorV3MiddleResult*>*)middleResults timeS:(double)timeS withErrorList:(NSMutableArray<NSString*>*) errorList;


/** 因帧id转时间可能会出现转换精度问题，所以在外部需要使用时间戳时，用该方法进行转换
 * @param index 帧ID
 * @param fps  帧率
 * @return 中间结果
 */
+(double)getTimeMsFromIndex:(int)index fps:(double)fps;



/**
 * @param path 解析素材的路径
 * @param videoName 素材标识符，与info的videoName含义相同
 * @param middleResult 输出参数：中间结果
 * @return 错误码
 */
//+ (NSError*)getMiddleResultByPath:(NSString*)path videoName:(NSString*)videoName toMiddleResult:(INSAutoEditorV3MiddleResult **)middleResult;

/**
 * @param extraEditorData 自动剪辑3.0文件尾字段
 * @param videoName 素材标识符，与info的videoName含义相同
 * @param error 错误
 * @return 错误码
 */
+ (nullable INSAutoEditorV3MiddleResult*)getMiddleResultByExtraEditorData:(INSExtraEditorData*)extraEditorData videoName:(NSString*)videoName isCycle:(BOOL)isCycle error:(NSError**)error;


/**
 * @param offscreenRender 更具需求传入不同的render，如果普通全景的，用sphericalPanoOffscreenRender，注意配置offset，fov，distance，以及gyroPlayer；如果是机内防抖的视频，则使用normalOffscreenRender，注意有些机型拍出来的视频可能需要做一些roll方向的旋转（如go2），这些都遵循播放页的设置即可
 * @param error error指针
 */
- (void)prepareAnalyzerWithOffscreenRender:(INSOffscreenRender * _Nullable)offscreenRender error:(NSError * _Nullable * _Nullable)error;


@end


NS_ASSUME_NONNULL_END
