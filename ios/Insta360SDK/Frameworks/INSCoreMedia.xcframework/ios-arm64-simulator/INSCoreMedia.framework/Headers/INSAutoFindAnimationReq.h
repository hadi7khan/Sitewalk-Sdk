//
//  INSAutoFindAnimationReq.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/11.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSPhotoBigboom.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSAutoFindAnimationReq : NSObject

- (void)setPath:(NSString* _Nonnull)path;

/// 根据大爆炸结果得到 quat 数组，大爆炸结果无效则得到空的 quat 数组
/// @param results 大爆炸算法结果
- (void)setBigBooomResults:(NSArray<INSPhotoBigboomResult*>*_Nullable)results;

/// @brief 设置运镜起始时间，如需使用，必须在 getRecorder() 前调用
/// 函数本意是为了根据设置的（而非json中的） start/endtime 生成运镜效果
/// 在 getRecorder() 后调用则失去了使用的意义
/// @param time - 新的运镜起始时间
- (void)setStratTimeStampMs:(double)time;

/// @brief 设置运镜结束时间，如需使用，必须在 getRecorder() 前调用
/// @param time - 新的运镜结束时间
- (void)setEndTimeStampMs:(double)time;

/// @brief 设置屏幕比例，便于camera fov转换，默认值 16/9.0
- (void)setAspect:(double)aspect;

@end

NS_ASSUME_NONNULL_END
