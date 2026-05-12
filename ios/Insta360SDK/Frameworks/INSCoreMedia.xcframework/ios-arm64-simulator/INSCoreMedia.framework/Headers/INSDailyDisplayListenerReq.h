//
//  INSDailyDisplayAnimationReq.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/9/19.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class INSAnimationState;

@interface INSDailyDisplayListenerReq : NSObject
@property (nonatomic, strong) INSAnimationState *beginState;
@property (nonatomic, strong) INSAnimationState *endState;
/**
 是否使用yFov, 默认YES, 为NO时使用xFov
 */
@property (nonatomic) BOOL isYFov;

/**
 初始化函数
 @param beginState 动画初始状态, 当为nil时表示，以当前画面的状态作为起始状态
 @param endState 动画结束状态
 @param duration 动画持续时间
 @return 实例对象
 */
- (instancetype) initWithBeginState:(INSAnimationState*_Nullable)beginState endState:(INSAnimationState*)endState duration:(double)duration;

@end

NS_ASSUME_NONNULL_END
