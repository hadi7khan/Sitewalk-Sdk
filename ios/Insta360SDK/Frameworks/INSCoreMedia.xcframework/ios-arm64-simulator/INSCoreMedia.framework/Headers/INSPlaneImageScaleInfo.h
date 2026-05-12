//
//  INSPlaneImageScaleInfo.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/11/28.
//  Copyright © 2023 insta360. All rights reserved.
//
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSPlaneImageScaleInfo : NSObject

@property (nonatomic) BOOL enablePinchGesture;
@property (nonatomic) BOOL enablePanGesture;
@property (nonatomic) BOOL enableDoubleTapGesture;
/// 图片最小缩放的倍数(手势结束后，倍数小于这个值会回弹到这个值)，默认值1.0
@property(nonatomic)float minScale;
/// 图片最大缩放的倍数(手势结束后，倍数大于这个值会回弹到这个值)，默认值5
@property(nonatomic)float maxScale;
/// 双击放大的倍数(初始状态双击)，默认值2
@property(nonatomic)float doubleClipScale;
/// 回弹动画持续时间，默认0.5s
@property(nonatomic)float animationDurationMs;

@property (nonatomic, copy) void (^isOutOfBoundsHorizontally)(BOOL);

@end

NS_ASSUME_NONNULL_END
