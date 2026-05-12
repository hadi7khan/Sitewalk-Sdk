//
//  INSHorizontalCorrector.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2024/5/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSLoadResult) {
    INSLoadResultSuccess = 0,
    INSLoadResultQuatListEmpty = -1,
    INSLoadResultDirectionOutOfAlgoRange = -10,
    INSLoadResultQuatDataNotValid = -11,
    INSLoadResultUnkownError = -1000
};

@interface INSRotateAnyAngleParam : NSObject
@property(nonatomic) int srcWidth;          // assetInfo获取Width
@property(nonatomic) int srcHeight;         // assetInfo获取Height
@property(nonatomic) float maxCorrectAngle; // 默认45.0f，由产品经理决定
@property(nonatomic) float dstAspectRatio;  // 纵横比 resolutionSizeHeight / resolutionSizeWidth
@property(nonatomic) float rollAngle;       // 旋转角度
@end

@interface INSRotate90AngleParam : NSObject
@property(nonatomic) int lastRotateAngle;          // assetInfo获取Width
@property(nonatomic) int curRotateAngle;         // assetInfo获取Height
@property(nonatomic) bool ingoreChangeHeightWidth;         // assetInfo获取Height
@end

@interface INSCorrectInputParam : NSObject

@property(nonatomic) int srcWidth;          // assetInfo获取Width
@property(nonatomic) int srcHeight;         // assetInfo获取Height 
@property(nonatomic) float maxCorrectAngle;   // 默认45.0f，由产品经理决定
@property(nonatomic) float dstAspectRatio;    // 纵横比 resolutionSizeHeight / resolutionSizeWidth
@end


@interface INSCorrectResult : NSObject

@property(nonatomic) double rollAngle;      //以度为单位。通过陀螺仪算法计算或通过手动调整设置,正值表示逆时针方向,负值表示顺时针方向
@property(nonatomic) double scaleRate;         //  只能通过陀螺算法进行计算
@property(nonatomic) float originAspectRatio;  //  原始横纵比
@property(nonatomic) float viewAspectRatio;   // 视图

@property(nonatomic) BOOL stretchSwitch; //这里供IAC1视频小程序使用 不要轻易设置 在自拍杆消除小程序中会将视频帧回旋，所以不需要拉伸
@end

@class INSVideoAsset;
@class INSQuaternionData;
@interface INSHorizontalCorrector : NSObject

-(instancetype)init NS_UNAVAILABLE;

// 文件尾无QuaternionData时使用的构造函数
-(nullable instancetype)initWithInputParam:(INSCorrectInputParam*)inputParam;

// 文件尾有QuaternionData时使用的构造函数
-(nullable instancetype)initWithQuaternionData:(INSQuaternionData*)quaternionData inputParam:(INSCorrectInputParam*)inputParam;

// 构建之后必须调用Commit 加载并检查结果
//-(INSLoadResult) CommitQuat;

// 第一种方法：通过手动调整得到校正结果
-(INSCorrectResult*)getManualAngleResult:(double)manualAngle;

// 第二种方法：得到算法推荐的结果
-(INSCorrectResult*)getAlgoSuggestedCorrectorResult;

// 让修正结果生效，结果可能来自getMannualAngleResult或getAlgoSuggestedCorrectorResult。
-(void) applyCorrectResult:(INSCorrectResult*)correctResult;

@end

NS_ASSUME_NONNULL_END
