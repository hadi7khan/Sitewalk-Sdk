//
//  INSTemplateAnimationReq.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSTemplateAnimationReq : NSObject

/// @brief 模版动画 json 文件
- (void)setPath:(NSString* _Nonnull)path;

/// @brief 设置运镜起始时间，单位毫秒
/// @param time - 新的运镜起始时间
- (void)setStratTimeStampMs:(double)time;

/// @brief 设置运镜结束时间，单位毫秒
/// @param time - 新的运镜结束时间
- (void)setEndTimeStampMs:(double)time;

/// @brief 设置屏幕宽高比例，便于camera fov转换，默认值 9.0/16.0
- (void)setXYAspect:(double)aspect;

@end

NS_ASSUME_NONNULL_END
