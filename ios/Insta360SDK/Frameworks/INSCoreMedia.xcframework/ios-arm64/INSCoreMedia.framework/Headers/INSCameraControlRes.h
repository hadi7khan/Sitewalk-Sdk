//
//  INSCameraControlRes.h
//  INSCoreMedia
//
//  Created by Moostar on 2023/7/19.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
NS_ASSUME_NONNULL_BEGIN

@class INSSampleGroup;
@class INSProjectionInfo;
@interface INSCameraControlRes : NSObject

@property (nonatomic) float XFov;
@property (nonatomic) float YFov;
@property (nonatomic) float distance;

@property (nonatomic) float yaw;
@property (nonatomic) float pitch;
@property (nonatomic) float roll;

@property (nonatomic) GLKQuaternion orientation;

@property (nonatomic) float cameraControlTimeMs;

@property (nonatomic) float aspect;

@property (nonatomic) float modelAlpha;

///相机最终的四元素，便于app和相机之间数据的回传
@property (nonatomic) GLKQuaternion realOrientation;

@property (nonatomic,nullable) INSSampleGroup *sampleGroup;

/// @brief 为 App提供的临时方法为了数据兼容
- (INSProjectionInfo *)toProjectionInfo;
+ (INSProjectionInfo *)toProjectionInfo:(INSCameraControlRes *)cameraControlRes;

@end

/// RenderInfo的信息 暂时放在这里 不属于特性 但是需要给到App

@interface INSRenderInfoRes: NSObject

@property (nonatomic) float renderFps;

@property (nonatomic) float renderWidth;

@property (nonatomic) float renderHeight;

@end


NS_ASSUME_NONNULL_END
