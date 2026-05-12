//
//  INSRectSpherePointReq.h
//  INSCoreMedia
//
//  Created by moonstar on 2025/1/23.
//  Copyright © 2025 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <GLKit/GLKVector3.h>

NS_ASSUME_NONNULL_BEGIN
@interface INSRectSpherePointReq: NSObject

@property (nonatomic,assign) CGRect rect;                          ///# 屏幕上的 rect 框，归一化【0，1】
@property (nonatomic,assign) GLKVector3 spherePointLeftTop;        ///# 球面上的点lefttop
@property (nonatomic,assign) GLKVector3 spherePointLeftBottom;     ///# 球面上的点leftbottom
@property (nonatomic,assign) GLKVector3 spherePointRightTop;       ///# 球面上的点righttop
@property (nonatomic,assign) GLKVector3 spherePointRightBottom;    ///# 球面上的点rightbottom

@end

NS_ASSUME_NONNULL_END
