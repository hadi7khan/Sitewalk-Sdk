//
//  INSMultiTargetAnalyze.h
//  INSCoreMedia
//
//  Created by Moonstar on 2023/10/7.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSampleGroup.h"
#import "INSVideoAsset.h"
#import "INSStabilizer.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMultiTargetAnalyzeConfig : NSObject

@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;

@property (nonatomic, nonnull, strong) INSStabilizer *stabilizer;

@property (nonatomic) bool visualDebug;

@property (nonatomic) bool timecostDebug;

@property (nonatomic, nonnull, copy) NSString* serializerProtubuf; ///# 生成的protobuf序列化的文件的全路径

@end

@interface INSMultiTargetAnalyze : NSObject

-(instancetype) initWithConfig:(INSMultiTargetAnalyzeConfig *)config;

/// @brief 将抽出的针送入分析算法 该分析算法的特征是 每 4 帧送入一帧分析
///        使用 flatrender 将输入的双鱼眼图渲染成平面经纬图
-(NSError* _Nullable) analyzeSampleGroup:(INSSampleGroup*) sampleGroup;

-(NSError* _Nullable) finish;

-(void) close;

@end


NS_ASSUME_NONNULL_END
