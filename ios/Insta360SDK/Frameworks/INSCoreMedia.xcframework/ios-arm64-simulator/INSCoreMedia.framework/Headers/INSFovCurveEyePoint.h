//
//  INSFovCurveEyePoint.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/7/17.
//  Copyright © 2017年 insta360. All rights reserved.
//  Modify Moonstar 2025/05/26

#import <Foundation/Foundation.h>
#import "INSFovInterpCurveTool.h"

NS_ASSUME_NONNULL_BEGIN


@interface INSFovCurveEyePointManager : NSObject

- (instancetype) initWithConfig:(INSFovInterCurveConfig*)config;

@property (nonatomic, strong, readonly) INSFovInterCurveConfig *config;

- (INSEyePoint*)getEyePointWithRatio:(float)ratio;

- (INSEyePoint*)getEyePointWithRealXFov:(float)realXFov;

- (INSEyePoint*)getEyePointWithCameraXFov:(float)cameraXFov distance:(float)distance;

// returns -1 upon invalid params
- (float)getRealXFovWithCameraXFov:(float)cameraXFov distance:(float)distance;

@end

NS_ASSUME_NONNULL_END
