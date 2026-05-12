//
//  INSCompositeSetup.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/11/18.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN



typedef NS_ENUM(NSUInteger, INSCompositeStrategy) {
    INSCompositeStrategyPlaneComposite = 0,
    INSCompositeStrategyFilterMerge,
};

@class INSRenderModel;
@class INSMetalFilter;

@interface INSCompositeSubModel : NSObject

@property (nonatomic) INSRenderModel *model;

@property (nonatomic) CGRect layout;

/// Pick one of 1 or 2, 2 is for 5.7k video source
@property (nonatomic) int textureCount;

- (instancetype)initWithRenderModel:(INSRenderModel *)model layout:(CGRect)layout textureCount:(int)textureCount;

@end


@interface INSCompositeSetup : NSObject

@property (nonatomic) INSCompositeSubModel *prevSubModel;

@property (nonatomic) INSCompositeSubModel *nextSubModel;

@property (nonatomic) INSCompositeStrategy strategy;

@property (nonatomic, nullable) INSMetalFilter *mergeFilter;

/// 控制是否不同子模块间共享同一帧的动态拼接和消色差计算结果
/// 1. 如果子渲染模型是在用不同视图渲染同相同的帧（单文件 Multiview 场景），
/// 且子模型应用的 offset、动态拼接、消色差等配置参数相同，建议设置为 AUTO, 该情况将尽可能开启帧算法结果共享。
/// 2. 不同文件的过场动画 CompositeRenderModel 不应该开启，因为 offset，防抖信息不相同。
/// 3. 非动态拼接等模型设置该变量无影响。
/// 默认为NO；
@property (nonatomic) BOOL sharedFrameAlgoData;


/// 默认为YES.
@property (nonatomic) BOOL enableDownSampling;

@end

NS_ASSUME_NONNULL_END
