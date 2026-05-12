//
//  INSAnalyzeRunner.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnalyzeConfigBase.h"
#import "INSAnalyzeDelegate.h"
#import "INSAnalyzeDataSource.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAnalyzeRunnerError) {
    /// @brief 将错误码划分为以下几类，每类分配一定的曹位
    INSAnalyzeRunnerErrorNone = 0,
    INSAnalyzeRunnerErrorGeneric = -1,
    
    /// @brief 输入config相关
    INSAnalyzeRunnerErrorConfig = -2411000,
    
    /// @brief 抽帧相关
    INSAnalyzeRunnerErrorExtractor = -2411100,
    
    /// @brief 渲染相关
    INSAnalyzeRunnerErrorRender = -2411200,
    
    /// @brief 算法相关
    INSAnalyzeRunnerErrorAlgorithm = -2411300,
    
    /// @brief 输出result相关
    INSAnalyzeRunnerErrorResult = -2411400,
    
    /// @brief 多线程相关
    INSAnalyzeRunnerErrorThread = -2411500,
};



@interface INSAnalyzeRunner : NSObject
- (instancetype)initWithConfig:(INSAnalyzeConfigBase *)config delegate:(id<INSAnalyzeDelegate>)delegate;
- (void)dataSource:(id<INSAnalyzeDataSource>)dataSource;
- (void)runAsync;
- (void)pauseAsync;
- (void)resumeAsync;
- (void)cancelAsync;
- (void)end;
@end

NS_ASSUME_NONNULL_END
