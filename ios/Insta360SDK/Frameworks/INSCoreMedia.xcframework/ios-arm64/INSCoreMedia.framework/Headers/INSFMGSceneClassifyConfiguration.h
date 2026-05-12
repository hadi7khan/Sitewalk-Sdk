//
//  INSSceneClassifyConfiguration.h
//  INSCoreMedia
//
//  Created by moonstar on 2022/11/16.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSFMGSceneClassifyResultState)
{
    INSFMGSceneClassifyResultStateSuccess             = 0,  //!< 成功
    
    INSFMGSceneClassifyResultStateInput               = 1,  //!< 输入错误
    
    INSFMGSceneClassifyResultStateAlgor               = 2,  //!< 算法错误
    
    INSFMGSceneClassifyResultStateVaild               = 3,  //!< 未准备好
};

/// 图片旋转角度 TODO: 后续放在组件里面一起做
typedef NS_ENUM(NSInteger, INSFMGSceneClassifyRotationAngle)
{
    
    INSFMGSceneClassifyRotationAngleCounterClockwise90  =  -1, //!< 逆时针旋转90°
    
    INSFMGSceneClassifyRotationAngleNone                =   0, //!< 不旋转
    
    INSFMGSceneClassifyRotationAngleClockwise90         =   1, //!< 顺时针旋转90°

    INSFMGSceneClassifyRotationAngleClockwise180        =   2, //!< 顺时针旋转180°
    
};

/// 场景结果
typedef NS_ENUM (NSInteger, INSFMGSceneClassifySceneResult)
{
    INSFMGSceneClassifySceneResultEmpty            =   -1,  //!< 无分类结果
    
    INSFMGSceneClassifySceneResultOther            =    0,  //!< 其他
    
    INSFMGSceneClassifySceneResultNature           =    1,  //!< 自然

    INSFMGSceneClassifySceneResultPark             =    2,  //!< 公园

    INSFMGSceneClassifySceneResultBeachOcean       =    3,  //!< 沙滩

    INSFMGSceneClassifySceneResultCity             =    4,  //!< 城市

    INSFMGSceneClassifySceneResultHome             =    5,  //!< 家庭

    INSFMGSceneClassifySceneResultFood             =    6,  //!< 食物

    INSFMGSceneClassifySceneResultSportsNormal     =    7,  //!< 运动

    INSFMGSceneClassifySceneResultBasketballField  =    8,  //!< 篮球场

    INSFMGSceneClassifySceneResultGym              =    9,  //!< 运动场/健身房

};

/// 年龄结果
typedef NS_ENUM (NSInteger, INSFMGSceneClassifyChildResult)
{
    INSFMGSceneClassifyChildResultEmpty            =   20,  //!< 无分类结果
    
    INSFMGSceneClassifyChildResultKidsOnly         =   21,  //!< 仅小孩

    INSFMGSceneClassifyChildResultKidsAdult        =   22,  //!< 亲子
};

//!<------------------------------------------------------------------------------>
//!<----------------------------------Objecet------------------------------------->
//!<------------------------------------------------------------------------------>

/// 追踪初始化参数
@interface INSFMGSceneClassifyConfiguration : NSObject

@property (nonatomic, copy) NSString * modelPath;                /// FMG 模型根路径，模型路径最后无反斜杠 /
 
@property (nonatomic, copy) NSString * cachePath;                /// 沙盒缓存路径

@property (nonatomic) int width;                           /// 缩放后的宽值

@property (nonatomic) int height;                          /// 缩放后的高值

@property (nonatomic) bool fmgDebug;                       /// 是否将中间数据写入缓存

@property (nonatomic) INSFMGSceneClassifyRotationAngle rotationAngle;  /// 旋转角度枚举值

@end

/// 场景识别结果返回
@interface INSFMGSceneClassifyResult : NSObject

@property (nonatomic)INSFMGSceneClassifyResultState state;  /// 状态结果

@property (nonatomic)INSFMGSceneClassifySceneResult scene;  /// 一级场景结果

@property (nonatomic)INSFMGSceneClassifyChildResult child;  /// 二级场景结果

@end

NS_ASSUME_NONNULL_END
