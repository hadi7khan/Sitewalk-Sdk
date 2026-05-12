//
//  INSSaliencyAnalyze.h
//  INSCoreMedia
//
//  Created by moonstar on 2023/9/27.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSampleGroup.h"
#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSSaliencyAnalyzeConfig : NSObject

@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;

@property (nonatomic, nonnull, strong) INSStabilizer *stabilizer;

@property (nonatomic) bool visualDebug;

@property (nonatomic) bool timecostDebug;

@property (nonatomic, nonnull, copy) NSString* serializerProtubuf;	 	///# 生成的protobuf序列化的文件的全路径

@property (nonatomic, nonnull, copy) NSString* forwardAnalyzeProtubuf;    ///# 前进方向protobuf序列化的文件的全路径
//model
@property (nonatomic, copy, nonnull) NSString* trackerModelDir;

@end

@interface INSSaliencyAnalyze : NSObject

-(instancetype) initWithConfig:(INSSaliencyAnalyzeConfig*)config;

/// @brief 将抽出的帧送入分析算法 该分析算法的特征是多轮算法识别和追踪
///        使用的 offscreen 不相同，因此会在底层创建两个不同的 render 保证渲染出正确的效果
///        同时该分析存在一定的前置条件需要将 前景方向的结果作为输入
-(NSError* _Nullable) analyzeSampleGroup:(INSSampleGroup*)sampeGroup;

-(NSError* _Nullable) finish;

/// @brief 释放销毁底层对象 在分析完成或必须手动调用 主要是保证底层离屏渲染组件销毁
///        如果不主动销毁 可能会影响到其他需要离屏渲染的分析算法
-(void) close;

@end


NS_ASSUME_NONNULL_END
