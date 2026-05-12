//
//  INSBMGAnimation.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2024/2/4.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSTrim;
@class INSPlayRateRange;
@class INSLookHerePoint;
@class INSProjectionInfo;
@class INSScreenRecorder;
@class INSTimeScale;
@class INSDisplay;
@class INSDisplayConfigManager;
@class INSMultipleInfo;
@class INSIntervalLookHerePoint;

/// 对现有的动画数据 INSLookHerePoint / INSScreenRecorder的包装
/// 底层对应c++跨平台的Animation对象

typedef NS_ENUM(NSInteger, INSRecursiveAnimationType){
    // 基础数据类型动画 (不能添加子动画，内部会断言)
    INSRecursiveAnimationTypeLookHerePoint,
    // 基础数据类型动画 (来自用户编辑，或者是算法分析，或者是预定义的json.) (不能添加子动画, 内部会断言)
    INSRecursiveAnimationTypeRecorder,
    // 复合类型的动画 （recorder包含LookHerePoint和recorder）
    INSRecursiveAnimationTypeOverlap,
    // Overlap but 算法推荐，有自定义的组合方式，只能组合Point
    INSRecursiveAnimationTypeOverlapAlgo,
    // 时间线上不重叠的动画的组合方式（以前的组合逻辑）最低层的必须是它.
    INSRecursiveAnimationTypeMultipleInfo,
};

/// 应用与multiple animation
typedef NS_ENUM(NSInteger, INSRecursiveAnimationHandleMode) {
    INSRecursiveAnimationHandleModeDefault = 0,
    INSRecursiveAnimationHandleModeSingleRecorder = 1,
};

@interface INSRecursiveAnimation : NSObject<NSSecureCoding,NSCopying, NSMutableCopying>

/// 默认初始化类型为 INSRecursiveAnimationTypeMultipleInfo
- (instancetype) init;

/// 初始化类型为 INSRecursiveAnimationTypeMultipleInfo
///    默认视角 + videoDuration
- (instancetype) initWithInitialProjection:(INSProjectionInfo*)initialProjection
                           videoDurationMs:(double)videoDuration;

/// 初始化类型为 INSRecursiveAnimationTypeLookHerePoint
- (instancetype)initWithLookHerePoint:(INSLookHerePoint *)point;

/// 初始化类型为 INSRecursiveAnimationTypeOverlap
- (instancetype)initWithRecorder:(INSScreenRecorder *)recorder;

/// 初始化类型为 INSRecursiveAnimationTypeMultipleInfo
- (instancetype)initWithMultipleInfo:(INSMultipleInfo *)multipleInfo;

/// app 可以不用关心具体类型
@property (nonatomic, assign, readonly) INSRecursiveAnimationType animationType;

/// 以下是 MultipleAnimation 的属性
@property (nonatomic) double videoDurationMs;
/// 设置底视角 默认视角
@property (nonatomic, strong) INSProjectionInfo *initialProjection;
@property (nonatomic, strong, nullable) INSTrim *trim;
@property (nonatomic, strong, nullable) NSArray<INSTimeScale*>* timeScales;
/// timeshift 4.0 小程序，使用single recorder
@property (nonatomic) INSRecursiveAnimationHandleMode handleMode;
/// 兼容旧的渲染
@property (nonatomic) BOOL disableFov;
@property (nonatomic, readonly) double playDuration;

/// 是否转场 + 画中画
@property (nonatomic) BOOL isCutscene;

/// 是否需要加入动画过渡, 默认是需要加入的
@property (nonatomic) BOOL isNeedAnimationTransition;

/// 子动画右侧是否需要动画过渡，若根节点的isNeedAnimationTransition为false则全部过渡都会删除，此配置会被忽略。
@property (nonatomic) BOOL needRightAnimation;

@property (nonatomic, strong, nullable, readonly) INSLookHerePoint *lookHerePoint;
@property (nonatomic, strong, nullable, readonly) INSScreenRecorder *recorder;

- (void)addAnimation:(nonnull INSRecursiveAnimation *)animation;
- (void)addAnimations:(nonnull NSArray<INSRecursiveAnimation *> *)animations;
/// 内部未深拷贝
- (NSArray<INSRecursiveAnimation *> *)getAnimations;

/// 支持递归移除子animation
- (void)recursiveRemoveAnimation:(NSString *)uniqueId;
- (void)removeAllAnimations;
/// 是地视角
- (bool)isNormalAnimation;

- (INSRecursiveAnimation*)animationWithDisplay:(INSDisplay*)display displayConfigManager:(INSDisplayConfigManager*)manager;

/// PB序列化转换方法
- (nullable NSData *)toDirectPBData;

/// PB反序列化转换方法
+ (nullable INSRecursiveAnimation *)createFromPBData:(NSData *)data;

/// 检查数据是否是ArchiveData
+ (BOOL)isArchiveDataFormat:(NSData *)data;

@end

NS_ASSUME_NONNULL_END
