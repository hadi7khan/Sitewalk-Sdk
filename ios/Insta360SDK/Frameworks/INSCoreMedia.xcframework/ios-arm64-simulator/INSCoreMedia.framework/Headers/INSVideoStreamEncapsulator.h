//
//  INSVideoStreamEncapsulator.h
//  INSCoreMedia
//
//  Created by zhou on 2025/7/3.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

#pragma mark- ======= Enum Define ======
typedef NS_ENUM(NSInteger, INSVideoStreamFormat) {
    INSVideoStreamFormatAll = 0,    // hls + dash
    INSVideoStreamFormatHls = 1,    // hls
    INSVideoStreamFormatDash = 2    // dash
};

#pragma mark- ======= Callback Define ======
/**
 * @brief 进度回调
 * @param progress 0 ~ 1
 */
typedef void (^ProgressBlock)(double progress);
/**
 * @brief 结果回调
 * @param code 0成功，非0失败
 * @param desc 错误描述
 */
typedef void (^ResultBlock)(int code, NSString *desc);

#pragma mark- ======= Class Define ======
#pragma mark Class=======INSVideoStreamEncapsulator
@class INSVideoStreamEncapsulatorConfig;
@interface INSVideoStreamEncapsulator : NSObject

- (instancetype)init;
/**
 * @brief 设置流媒体封装配置
 * @param config see {@link INSVideoStreamEncapsulatorConfig}
 */
- (void)setConfig:(INSVideoStreamEncapsulatorConfig *)config;
/**
 * @brief 视频流媒体封装
 * @param inputPath 输入的视频文件路径
 * @param outputDir 切片存放的目录
 * @param progressBlock 进度回调
 * @param resultBlock 结果回调
 */
- (void)generateStream:(NSString *)inputPath
            outputDir:(NSString *)outputDir
            progressBlock:(ProgressBlock)progressBlock
            resultBlock:(ResultBlock)resultBlock;

-(void)interrupt;

@end

#pragma mark Class=======INSVideoStreamEncapsulatorConfig
@interface INSVideoStreamEncapsulatorConfig: NSObject
/// 流媒体格式, see {@link INSVideoStreamFormat}
@property (nonatomic, assign) INSVideoStreamFormat format;
/// 单位s，每个切片长度
@property (nonatomic, assign) int sliceDuration;
/// 单位ms，输入视频起始时间
@property (nonatomic, assign) int startTimeMs;
/// 单位ms，输入视频结束时间
@property (nonatomic, assign) int endTimeMs;
@end

NS_ASSUME_NONNULL_END
