//
//  INSVisionStabGenerator.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2022/11/7.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@class INSExporterInfo;

// 优先级: 【error_code不为0表示失败或主动取消】 > 【finished为true表示成功完成】 > progress更新UI进度显示
// 原因: 需分割帧数为估算，完成时的progress值未必恰好等于1，需结合finished判断
typedef void (^INSVisionStabGeneratorProgressCallback)(double progress, bool finished, int error_code);

@interface INSVisionStabConfiguration : NSObject

@property (nonatomic, copy) NSString *url;                                        // 视频路径
@property (nonatomic) NSString *binary_url;                                 // 二进制数据路径
@property (nonatomic) INSExporterInfo *outputExporterInfo;                  // 导出信息
@property (nonatomic) INSVisionStabGeneratorProgressCallback progress;      // 导出进度回调
@property (nonatomic) NSNumber *fovThreshToBeLongFocus;                     // 两个方向的fov均小于该值时，认为是长焦，强制使用2d防抖

@end

@interface INSVisionStabGenerator : NSObject

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithConfiguration:(INSVisionStabConfiguration *)configuration;

- (void)process;

- (void)stop;

@end

NS_ASSUME_NONNULL_END
