//
//  INSLensOffset.h
//  INSVideoPlayApp
//
//  Created by pwx on 7/12/15.
//  Copyright © 2015年 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, INSLensType) {
    INSLensTypeUnknown = 0,
    INSLensTypeC = 2,
    INSLensTypeNewLite = 3,
    INSLensTypeOne = 13,
    INSLensTypePhilips = 14,
    INSLensTypeLite = 15,
    INSLensTypeNanoS = 16,
    INSLensTypeOneWaterproof = 17,
    INSLensTypePanoClip_2 = 23,

    INSLensTypeOne2 = 19,
    INSLensTypeOneXDivingWater = 24,
    INSLensTypeOneXWaterproof = 27,
    INSLensTypeOneXDivingAir = 29,

    INSLensTypeGo = 30,

    INSLensTypeEVO = 32,

    INSLensTypeOneR577Wide = 34,
    INSLensTypeOneR283Wide = 35,
    INSLensTypeOneR586Wide = 58,
    INSLensTypeOneR577Pano = 33,
    INSLensTypeOneR577PanoDiving = 38,
    INSLensTypeOneR577PanoDivingWater = 40,
    INSLensTypeOneR577PanoProtect = 39,
    INSLensTypeOneR577PanoX2Protect = 51,
    INSLensTypeOneR577PanoSphereProtect = 59,

    INSLensTypeOneX2 = 41,
    INSLensTypeOneX2DrivingWater = 43,
    INSLensTypeOneX2SphereDrivingWater = 53,
    INSLensTypeOneX2DrivingAir = 44,
    INSLensTypeOneX2SphereDrivingAir = 54,
    INSLensTypeOneX2Protect = 52,
    INSLensTypeOneX2SphereProtect = 42,

    INSLensTypeOneH = 45,
    INSLensTypeGo2 = 50,
    INSLensTypeOneRS577Wide = INSLensTypeOneR577Wide,
    INSLensTypeOneRS577Pano = INSLensTypeOneR577Pano,
    INSLensTypeOneRS283Wide = INSLensTypeOneR283Wide,
    INSLensTypeOneRS283FishEye = 62,
    INSLensTypeOneRS586Pantilt = 63,
    INSLensTypeOneRS283Protect = 64,
    INSLensTypeOneRS586Wide = INSLensTypeOneR586Wide,
    INSLensTypeOneRS586WideAlias74 = 74,
    INSLensTypeOneRS586WideAlias75 = 75,
    INSLensTypeOneX3586PanoLianChuang = 70,
    INSLensTypeOneX3586PanoHongJing = 71,

    INSLensTypeOneX3586HongJingProtect = 76,       // onex3 glass protector
    INSLensTypeOneX3586HongJingSphereProtect = 77, // onex3 sphere and plastic protector
    INSLensTypeOneX3586HongJingDrivingWater = 78,
    INSLensTypeOneX3586HongJingDrivingAir = 79,
    INSLensTypeIAC1 = 80,
    INSLensTypeGo3 = 81,
    INSLensTypeGo3SE = 82,
    INSLensTypeOneX3SphereProtectPlasticMergeGlass = 84,
    INSLensTypeOneX4586PanoHongJing = INSLensTypeOneX3586PanoHongJing,
    INSLensTypeOneX3586HongJingDivingVer2Water = 86,
    INSLensTypeOneX3586HongJingDivingVer2Air = 87,

    INSLensTypeIAC2 = 89,
    INSLensTypeGo3S = 102,
    INSLensTypeIAC2AAC = 103,
    INSLensTypeGo3SSphere = 111,

    INSLensTypeOneX4SphereProtectGlass = 106,
    INSLensTypeOneX4SphereProtectPlasticCement = 107,
    INSLensTypeOneX4SphereProtectPlasticMergeGlass = 108,

    INSLensTypeA3 = 113,
    INSLensTypeA3SphereProtectPlasticCement = 115,
    INSLensTypeA3DivingWater = 117,
    INSLensTypeA3DivingAir = 118,
    
    INSLensTypeIAC3 = 126,

    INSLensTypeB2 = 131,
    INSLensTypeB2LG = 142,
    INSLensTypeB2ASProtectHJ = 140,
    INSLensTypeB2ASProtectLG = 141,
    INSLensTypeTC4 = 132,
};

typedef NS_ENUM(NSInteger, INSOffsetVision){
    INSOffsetVisionC1 = 4,              //nano
    INSOffsetVisionC2 = 5,              //one 
    INSOffsetVisionC3 = 9,              //one 2
    INSOffsetVisionC4 = 11,             //CAM_3D
};


typedef NS_ENUM(NSInteger, INSLensVersion)
{
    INSLensVersionUNKOWN    = -1,
    INSLensVersionB0        =  0,
    INSLensVersionB1        =  1,
    INSLensVersionB2        =  2,
    INSLensVersionB3        =  3,        // B sync
    INSLensVersionC1        =  4,        // C, nano, EVO
    INSLensVersionC2        =  5,        // ONE
    INSLensVersionPRO1      =  6,        // PRO1
    INSLensVersionPRO2      =  7,        // PRO1 VERION 2, PRO2
    INSLensVersionPRO3      =  8,        // flip 1\3\5
    INSLensVersionC3        =  9,        // ONE 2
    INSLensVersionTitanVer  =  10,       // TITAN
    INSLensVersionC4        =  11,       // EVO_3D
    INSLensVersionC5        =  12,       // AKIKO
};

NS_ASSUME_NONNULL_BEGIN

@interface INSLensOffset : NSObject

- (instancetype) initWithOffset:(NSString*)offset;

//获取镜头
- (NSArray*_Nullable) getLens;

/**
 *  与offset比较是否相等
 *  @param offset offset值
 *  @param diff   比较差值，在此范围内float类型看做相等
 *  @return offset有效且相等返回YES，无效或不等返回NO
 */
- (BOOL) isEqualOffset:(NSString*)offset diff:(float)diff;


/**
 *  监测offset是否有效
 *  @param offset 相机offset
 *  @return 有效offset返回YES，无效返回NO
 */
+ (BOOL) isValidOffset:(NSString*)offset;

/**
 *  比较offset1和offset2参数是否相等
 *  @param offset1 offset1值
 *  @param offset2 offset2值
 *  @param diff    比较差值，在此范围内float类型看做相等
 *  @return offset有效且相等返回YES，无效或不等返回NO
 */
+ (BOOL) compareOffset:(NSString*)offset1 another:(NSString*)offset2 diff:(float)diff;


/**
 *  检测offset对应镜头类型
 *
 *  @param offset offset
 *  @return 镜头类型
 */
+ (INSLensType)lensTypeWithOffset:(NSString *)offset;





@property (nonatomic) BOOL isValid;                         //判断镜头是否有效
@property (nonatomic, assign) int fisheyeClipAngle;         //镜头融合使用的剪切角
@property (nonatomic, assign) int lensType;                 //镜头类型
@property (nonatomic, assign) int offsetVersion;            //offset版本信息
@property (nonatomic, assign) INSLensVersion lensVersion;   //镜头版本


@end

NS_ASSUME_NONNULL_END
