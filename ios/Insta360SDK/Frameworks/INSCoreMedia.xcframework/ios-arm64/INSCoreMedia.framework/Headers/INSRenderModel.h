//
//  INSRenderModel.h
//  INSCoreMedia
//
//  Created by HFY on 2022/2/14.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderModelType.h"
#import <GLKit/GLKit.h>
NS_ASSUME_NONNULL_BEGIN
@class INSHorizontalCorrector;
@interface INSRenderModel : NSObject

/// 构建renderModel的必要组件，涉及offset，动态拼接算法
///
/// copy 关键字方便不同render使用相同的配置
///
/// Important!
/// It is recommended to update a INSRenderModelType via pass a new object, but not just motify the params in it.
/// If you have to do this, which we call hot-update, you must call  {@link hotUpdateRenderModelType}  and return YES.
/// If the hot-update function return NO, means you can only update modelType through creating a new object.
/// For now, the displayType and imageLayout is not support hot update.
@property (nonatomic, copy) INSRenderModelType *modelType;

/// 滤镜信息，支持动态更新filter内部的效果参数，不需要重新构建对象
@property (nullable, nonatomic, strong) NSArray<INSMetalFilter *> *filters;

/// 防抖信息，支持动态更新stabilizer内部的防抖参数，不需要重新构建对象
@property (nullable, nonatomic, strong) INSSequenceStabilizer *stabilizer;

// only applied to plane stitching render models
@property (nonatomic) INSPlaneStitchRotationMode planeStitchRotationMode;

// only applied to sphere render models
@property (nonatomic) INSSphereModelCameraControllerParam *sphereModelCameraControllerParam;

// 通知render更新了render
@property (nonatomic, readonly) BOOL needUpdate;

//@property (nullable, nonatomic, strong) INSHorizontalCorrector *horizontalCorrector;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithRenderModelType:(INSRenderModelType *)type;

@end


NS_ASSUME_NONNULL_END
