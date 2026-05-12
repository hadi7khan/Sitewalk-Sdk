//
//  INSApeiRecorder.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/3/25.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <INSCoreMedia/INSCoreMedia.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSApeiRecorder : INSScreenRecorder

/// 是否开启曲线优化
@property (nonatomic, assign) bool isOptim;
/// 是否开启曲线重构
@property (nonatomic, assign) bool isRefactor;
/// 是否开启去畸变
@property (nonatomic, assign) bool deDistortion;

@end

NS_ASSUME_NONNULL_END
