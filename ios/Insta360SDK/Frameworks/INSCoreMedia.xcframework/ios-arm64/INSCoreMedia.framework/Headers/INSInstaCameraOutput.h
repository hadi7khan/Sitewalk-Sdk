//
//  INSInstaCameraOutput.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2024/11/5.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSInstaCameraOutput : NSObject

@property (nonatomic, readonly) UIView *renderView;

- (instancetype)initWithFrame:(CGRect)frame;

//- (UIPanGestureRecognizer *)panGesture;
//- (UIPinchGestureRecognizer *)pinchGesture;
//- (UITapGestureRecognizer *)doubleTapGesture;

@end

NS_ASSUME_NONNULL_END
