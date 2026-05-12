//
//  INSApeiEstimate.h
//  APEI Estimate Tool Objective-C Wrapper
//
//  Created by tianbao wang on 2025/7/30.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NSString *INSApeiEstimateType NS_STRING_ENUM;

static INSApeiEstimateType const INSApeiEstimateType_ModelCost = @"loadModelCost";
static INSApeiEstimateType const INSApeiEstimateType_RideSceneCost = @"rideSceneCost";
static INSApeiEstimateType const INSApeiEstimateType_BackendCostFactor = @"backendCostFactor";
static INSApeiEstimateType const INSApeiEstimateType_FrameCost = @"FrameCost";
/**
 * APEI 成本估算结果中的阶段成本信息
 */
@interface INSPhaseCost : NSObject

@property (nonatomic, copy) NSString *phaseName;  // 阶段名称
@property (nonatomic, assign) long cost;           // 阶段成本

- (instancetype)initWithPhaseName:(NSString *)phaseName cost:(long)cost;

@end

/**
 * APEI 成本估算结果
 */
@interface INSApeiEstimateResult : NSObject

@property (nonatomic, strong) NSArray<INSPhaseCost *> *phases;  // 各阶段成本列表

- (instancetype)initWithPhases:(NSArray<INSPhaseCost *> *)phases;

- (NSString *)toJSONString;
@end

/**
 * APEI 成本估算工具
 * 封装了 C++ 的 ApeiEstimateTool 功能
 */
@interface INSApeiEstimate : NSObject

/**
 * 初始化 APEI 估算工具
 * @param commonInfoRoot 通用信息根目录路径
 */
+ (void)initializeWithCommonInfoRoot:(NSString *)commonInfoRoot;

/**
 * 估算 APEI 算法执行成本
 * @param apeiRoot APEI 根目录路径
 * @param trimStart 裁剪开始时间（毫秒）
 * @param trimEnd 裁剪结束时间（毫秒）
 * @param analyseFps 分析帧率
 * @param width 视频宽度
 * @param height 视频高度
 * @param saveDebugFrame 是否保存调试帧
 * @param totalDuration 总时长（毫秒）
 * @return 成本估算结果，如果估算失败返回 nil
 */
+ (nullable INSApeiEstimateResult *)estimateCostWithApeiRoot:(NSString *)apeiRoot
                                                   trimStart:(double)trimStart
                                                     trimEnd:(double)trimEnd
                                                 analyseFps:(double)analyseFps
                                                       width:(int)width
                                                      height:(int)height
                                             saveDebugFrame:(BOOL)saveDebugFrame
                                              totalDuration:(double)totalDuration;

@end

NS_ASSUME_NONNULL_END 
