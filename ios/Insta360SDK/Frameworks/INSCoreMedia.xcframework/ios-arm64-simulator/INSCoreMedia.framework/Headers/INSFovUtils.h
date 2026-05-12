//
//  FovUtils.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/6.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSFovUtils : NSObject
/// @bried degree transform to radian
+ (float)d2r:(float)degree;
/// @bried radian transform to degree
+ (float)r2d:(float)radian;
/// @bried xfov transform to yfov
+ (float)xFov2yFov:(float)aspect xFov:(float)xFov;
/// @bried yfov transform to xfov
+ (float)yFov2xFov:(float)aspect yFov:(float)yFov;

/// 根据当前初始fov与rect，换算当fov变化后，映射出的新的rect
/// - Parameters:
///   - fov: 实时x fov，in degree
///   - srcFov: 初始x fov， in degree
///   - srcRect: 初始框
///   - screenWidth: render画面的宽度
///   - screenHeight: render画面的高度   
+ (CGRect)screenRectWithFov:(float)fov srcFov:(float)srcFov srcRect:(CGRect)srcRect screenWidth:(float)screenWidth screenHeight: (float)screenHeight;


///- Parameters:
///- inputRect:归一化rect
///- inputQuat: current render quat
///- inputRatio: width / height
///- inputFov: degree
///- inputDistance: in radius
///- oututQuat: new render quat
///- outputFov: new fov
///- outputRatio: width / height
///- outputDistance: out radius
///- return 归一化结果

+ (CGRect)convertRects:(CGRect)inputRect inputQuat:(GLKQuaternion)inputQuat inputRatio:(float)inputRatio inputFov:(float)inputFov inputDistance:(float)inputDistance
            outputQuat:(GLKQuaternion)oututQuat outputFov:(float)outputFov outputRatio:(float)outputRatio outputDistance:(float)outputDistance;
@end

NS_ASSUME_NONNULL_END
