//
//  Header.h
//  INSCoreMedia
//
//  Created by insta360 on 2025/4/2.
//  Copyright © 2025 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
NS_ASSUME_NONNULL_BEGIN
// 预处理配置基础信息
@class INSModelIDPath;
@interface INSUnderWaterPrecomputionInfo2 : NSObject

//@property(nonatomic)NSString* neuralPresetModelPath;
//
//@property(nonatomic)NSString* featModelPath;
//
@property(nonatomic)NSString* vecDataBasePath;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* models;    // 需使用模型分层方式接入

@property(nonatomic)int topK;                                      // 风格数量

@property(nonatomic)float lutUpdateRatio;                          // 帧间平滑策略 默认0.2

@property(nonatomic)float totalStrength;                           // 整体调节强度，默认1.0（整体强度包括亮度)

@property(nonatomic)float luminanceStrength;                       // 亮度的调节强度，默认0.5

@property(nonatomic)float fps;                                     // 帧率

@end

// AI推荐风格
@interface INSRecentStyleResult : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

// AI风格结果序列化 <video + style, result>
-(nullable NSData*) getStyleResultBufferData;

@end

// AI推荐和最近风格生成器，用于加载buffer，提供滤镜输入
@interface INSStyleResultGenerator : NSObject
// 反序列化生成style方法，提供Debug功能，供感知
+(nullable INSRecentStyleResult*) generateResultWithBuffer:(NSData*)buffer styleDebugFileName:(nullable NSString *)styleDebugFileName;

@end


@interface INSUnderWaterPrecompution2 : NSObject

-(nullable instancetype)initWithInfo:(INSUnderWaterPrecomputionInfo2*)underWaterPrecomputionInfo;

/* 增加拷贝方法对画中画及转场的情况进行复制重创建
    *   1. 画中画小窗滤镜一定clone，小窗几个数量clone几次, 主窗暂时先复用吧
    *   2.转场区间的 [prev | next] 区间都copy，或者next区间复用，prev区间, next复用的话出转场能衔接上没有突变效果没问题，都clone
 */
-(nullable INSUnderWaterPrecompution2*)ClonePrecompution;

// 从A风格切到B风格时，提供APP调用风格重置接口
-(void)resetResultStyle;

// 推荐使用接口2分析，rootOutputPath根目录下存放风格结果缩略图 返回值<风格index, 风格缩略图路径>
-(NSMutableDictionary<NSNumber*, NSString *>*)GetAndWriteTokStyleImage2:(NSString*)rootOutputPath
                                                                 image:(UIImage*)image
                                                             styleNames:(NSMutableArray<NSString *>*_Nonnull*_Nonnull)styleNames;
// 获取指定AI风格的结果，送帧分析后调用，否则结果为空
-(nullable INSRecentStyleResult*)GetStyleByIndex:(int)selectIndex styleDebugFileName:(nullable NSString *)styleDebugFileName;

@end
NS_ASSUME_NONNULL_END
