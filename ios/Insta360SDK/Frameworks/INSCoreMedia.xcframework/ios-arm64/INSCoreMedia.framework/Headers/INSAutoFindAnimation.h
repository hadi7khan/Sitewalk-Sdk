//
//  INSAutoFind.h
//  INSCoreMedia
//
//  Created by dml on 2022/8/8.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnimationRecorder.h"
#import <INSCoreMedia/INSPhotoBigboom.h>
#import "INSDisplayConfigManager.h"

NS_ASSUME_NONNULL_BEGIN

@class INSAnimationRecorder;

@interface INSAutoFindAnimation : NSObject <NSSecureCoding, NSCopying, NSMutableCopying>

- (NSString*)getPath;

- (BOOL)setPath:(NSString* _Nonnull)path;

/// 传入1:1曲线工具
- (BOOL)setPath:(NSString* _Nonnull)path fovInterpCurve:(INSFovInterpCurveTool * _Nullable)fovInterpCurve manager:(INSDisplayConfigManager * _Nullable)manager;

/// 根据大爆炸结果得到 quat 数组，大爆炸结果无效则得到空的 quat 数组
/// @param results 大爆炸算法结果
/// @return True represents success
- (BOOL)setBigBooomResults:(NSArray<INSPhotoBigboomResult*>*_Nullable)results;

/// @brief 设置运镜起始时间，如需使用，必须在 getRecorder() 前调用
/// 函数本意是为了根据设置的（而非json中的） start/endtime 生成运镜效果
/// 在 getRecorder() 后调用则失去了使用的意义
/// @param time - 新的运镜起始时间
- (void)setStratTimeStampMs:(double)time;

/// @brief 设置运镜结束时间，如需使用，必须在 getRecorder() 前调用
/// @param time - 新的运镜结束时间
- (void)setEndTimeStampMs:(double)time;

- (nullable INSAnimationRecorder *)getRecorder;

- (BOOL)isEmpty;

/// 设置 display
- (void)setDisplay:(INSDisplay *)display;

@end

NS_ASSUME_NONNULL_END
