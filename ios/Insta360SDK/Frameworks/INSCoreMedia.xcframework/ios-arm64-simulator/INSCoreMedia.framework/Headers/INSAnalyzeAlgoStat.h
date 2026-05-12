//
//  INSAnalyzeAlgoStat.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/6/10.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnalyzeConfigBase.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAnalyzeAlgoMemoryState) {
    INSAnalyzeAlgoMemoryStateInit = 0,                  // 初始化
    INSAnalyzeAlgoMemoryStateProcess,               // 正处理
    INSAnalyzeAlgoMemoryStatePause,                 // 暂停
    INSAnalyzeAlgoMemoryStateResume,                // 恢复
    INSAnalyzeAlgoMemoryStateCancel,                // 取消
    INSAnalyzeAlgoMemoryStateRelease,               // 执行了 Release 函数
};

@interface INSAnalyzeAlgoModelInfo : NSObject

@property (nonatomic) int modelID;                    // 模型 ID，<= 0 表示没有获取到
@property (nonatomic, copy) NSString* modelName;      // 模型名，去除了绝对路径

@end

@interface INSAnalyzeAlgoMemoryStateWrap : NSObject

/// 算法类型
@property (nonatomic, assign) INSAnalyzeAlgoType algoType;
/// 名字说明
@property (nonatomic, copy) NSString *algoName;
/// 算法内存状态
@property (nonatomic, assign) INSAnalyzeAlgoMemoryState memoryState;
/// 模型信息
@property (nonatomic, strong) NSArray<INSAnalyzeAlgoModelInfo *> *modelInfos;

@end


/**
 *  本类的意图是：
 *     统计算法运行过程中的状态，供性能分析的人员进行分析
 *
 *     某个类型的算法，有多少个实例，每个实例的状态
 */
@interface INSAnalyzeAlgoStat : NSObject

/// 根据类型查找单个算法
+ (NSArray<INSAnalyzeAlgoMemoryStateWrap *> *)findAlgo:(INSAnalyzeAlgoType)algoType;

/// 获取所有正在内存中跑的算法
+ (NSArray<NSArray<INSAnalyzeAlgoMemoryStateWrap *> *> *)findAllAlgo;

@end

NS_ASSUME_NONNULL_END
