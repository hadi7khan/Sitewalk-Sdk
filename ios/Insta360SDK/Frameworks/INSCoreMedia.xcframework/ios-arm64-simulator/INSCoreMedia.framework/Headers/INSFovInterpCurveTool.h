//
//  INSFovInterpCurveTool.h
//  INSCoreMedia
//
//  Created by moonstar on 2025/2/18.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSEyePoint.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSFovInterCurveConfig : NSObject

@property (nonatomic) float aspect;                     ///     当前的 aspect 比例 GetAspect()
@property (nonatomic) double startRealyFovDegree;       ///     panini模型开启 fov [real yFov]
@property (nonatomic) double endRealyFovDegree;         ///     panini模型结束 fov [real yFov]
@property (nonatomic) bool isDewarp;                    ///     是否开启去畸变
@property (nonatomic) bool debug;                       ///     是否开启打印日志
@property (nonatomic) NSArray<INSEyePoint*>* eyePoints; ///     复用 EyePoint

@end



@interface INSFovInterpCurveTool : NSObject

-(instancetype) initWithConfig:(INSFovInterCurveConfig*)config;

///@note: 我们在对外统一提供的输出是: cameraXFov Degree | distance [0-800]

/**
 * @brief: getModelAlphaWith 获取 modelAlpha
 * @param xFovRad  xFov 弧度
 * @param distance1 distance 0-1
 * @param aspect 宽高比
 * @return modelAlpha [0-1]
 */
- (double) getModelAlphaWithXFovRad:(double)xFovRad distance1:(double)distance1 aspect:(float)aspect;

/**
 * @brief: getModelAlphaWith 获取 modelAlpha
 * @param xFovDeg  xFov 角度
 * @param distance800 distance 0-800
 * @param aspect 宽高比
 * @return modelAlpha [0-1]
 */
- (double) getModelAlphaWithXFovDeg:(double)xFovDeg distance800:(double)distance800 aspect:(float)aspect;


/**
 * @brief: getModelAlphaWith 获取 modelAlpha
 * @param yFovRad  yFov 弧度
 * @param distance1 distance 0-1
 * @return modelAlpha [0-1]
 */
- (double) getModelAlphaWithYFovRad:(double)yFovRad distance1:(double)distance1;

/**
 * @brief: getModelAlphaWith 获取 modelAlpha
 * @param yFovDeg  yFov 角度
 * @param distance800 distance 0-800
 * @return modelAlpha [0-1]
 */
- (double) getModelAlphaWithYFovDeg:(double)yFovDeg distance800:(double)distance800;



/**
 * @brief: getInterpCurvePointWithRad  通过 realXFovRad 获取 fov插值曲线上的点
 * @param realXFovRad  弧度
 * @return INSEyePoint 中的 fov: xCameraFovDeg | distance: 0-800
 */
- (INSEyePoint*) getInterpCurvePointWithRealXFovRad: (double)realXFovRad;

/**
 * @brief: getInterpCurvePointWithDeg  通过 realXFovDeg 获取 fov 插值曲线上的点
 * @param realXFovDeg   角度
 * @return INSEyePoint 中的 fov: xCameraFovDeg | distance: 0-800
 *
 */
- (INSEyePoint*) getInterpCurvePointWithRealXFovDeg: (double)realXFovDeg;


/**
 * @brief: getConfigMaxFovDeg 获取当前最大的realXfov deg
 *
 */
- (double) getConfigMaxRealXFovDeg;

/**
 * @brief: getConfigMinRealXFovDeg 获取当前最小的realXfov deg
 *
 */
- (double) getConfigMinRealXFovDeg;

/**
 * @brief: getRealXFovWith  通过 CameraXFovRad 获取 RealXFov
 * @param xFovRad   cameraXFov 弧度
 * @param distance1 [0-1]
 * @return realXFov  角度
 *
 */
+ (double) getRealXFovRadWithXFovRad:(double)xFovRad distance1:(double)distance1;

/**
 * @brief: getRealXFovWith  通过 CameraXFovDeg 获取 RealXFov
 * @param xFovDeg   cameraXFov 角度
 * @param distance800 [0-800]
 * @return realXFov  角度
 *
 */
+ (double) getRealXFovDegWithXFovDeg:(double)xFovDeg distance800:(double)distance800;



-(INSFovInterCurveConfig*)getConfig;

@end






NS_ASSUME_NONNULL_END
