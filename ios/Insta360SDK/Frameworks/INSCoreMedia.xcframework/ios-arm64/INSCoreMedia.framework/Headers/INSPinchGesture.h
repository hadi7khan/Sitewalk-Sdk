//
//  INSPinchGesture.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/6/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSEyePoint.h"
#import "INSCameraControlRes.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSPinchGestureInfoReq : NSObject

@property (nonatomic) bool enable;
@property (nonatomic) float limit;

@end

typedef NS_ENUM(NSInteger, INSPinchGestureInstanceType) {
    INSPinchGestureInstanceTypePinchBegin,
    INSPinchGestureInstanceTypePinchInProgress,
    INSPinchGestureInstanceTypePinchEnd,
    INSPinchGestureInstanceTypeReboundBegin,
    INSPinchGestureInstanceTypeReboundEnd,
};

@interface INSPinchGestureInstanceRes : NSObject

- (instancetype) init NS_UNAVAILABLE;
@property (nonatomic, readonly) INSPinchGestureInstanceType type;
@property (nonatomic) float fov;
@property (nonatomic) float distance;
@property (nonatomic) float windowIndex;    // 窗口下标，-1表示主窗，[0, +00)表示画中画小窗
@property (nonatomic) INSCameraControlRes *cameraControlRes;

@end

NS_ASSUME_NONNULL_END
