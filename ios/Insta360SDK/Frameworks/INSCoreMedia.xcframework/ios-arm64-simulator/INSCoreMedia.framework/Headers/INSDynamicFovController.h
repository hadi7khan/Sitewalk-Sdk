//
//  INSDynamicFovController.h
//  INSCoreMedia
//
//  Created by 那强 on 2024/3/31.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSScreenTrackerFovParam;

typedef INSScreenTrackerFovParam INSDynamicFovParam;

/// 根据当前fov以及目标框，调整当前fov的解决方案
@interface INSDynamicFovController : NSObject

@property (nonatomic, readonly) INSDynamicFovParam *param;

@property (nonatomic, readonly) CGFloat renderWidth;

@property (nonatomic, readonly) CGFloat renderHeight;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithParam:(INSDynamicFovParam *)param renderWidth:(CGFloat)renderWidth renderHeight:(CGFloat)renderHeight;

/// @param rect 相对(screenWidth, screenHeight) 的rect
/// @return: fov in degree.
- (double)getRecommendFovWithRect:(CGRect)rect;


@end

NS_ASSUME_NONNULL_END
