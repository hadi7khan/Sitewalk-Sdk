//
//  INSHerofollowAnalyze.h
//  INSCoreMedia
//
//  Created by moonstar on 2023/9/23.
//  Copyright © 2023 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>
#import "INSSampleGroup.h"
#import "INSVideoAsset.h"
#import "INSStabilizer.h"


NS_ASSUME_NONNULL_BEGIN

@interface INSHerofollowAnalyzeConfig : NSObject

@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;

@property (nonatomic, nonnull, strong) INSStabilizer *stabilizer;

@property (nonatomic) bool visualDebug;

@property (nonatomic) bool timecostDebug;

@property (nonatomic,nonnull, copy) NSString* serializerProtubuf; ///# 生成的protobuf序列化的文件的全路径

@end


@interface INSHerofollowAnalyze : NSObject

-(instancetype) initWithConfig:(INSHerofollowAnalyzeConfig*)config;

/// @brief 将抽出的帧送入分析算法 该分析算法的特征是会进行两轮抽帧算法进行分析
///        使用的 offscreen 相同，不需要在中间重建渲染 Render
///        两次抽帧均需要送入Key Frame ，具体的抽帧的时间可以通过打开debug查看
-(NSError* _Nullable) analyzeSampleGroup:(INSSampleGroup*)sampeGroup;

-(NSError* _Nullable) finish;

/// @brief 释放销毁底层对象 在分析完成或必须手动调用 主要是保证底层离屏渲染组件销毁
///        如果不主动销毁 可能会影响到其他需要离屏渲染的分析算法
-(void) close;

@end


NS_ASSUME_NONNULL_END
