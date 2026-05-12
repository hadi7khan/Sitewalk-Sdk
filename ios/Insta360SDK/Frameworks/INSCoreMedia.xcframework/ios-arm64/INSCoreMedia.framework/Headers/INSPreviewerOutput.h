//
//  INSPreviewerOutput.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/6.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSPreviewerOutput : NSObject

@property (nonatomic, readonly) UIView *renderView;

- (instancetype)initWithFrame:(CGRect)frame;

- (UIPanGestureRecognizer *)panGesture;
- (UIPinchGestureRecognizer *)pinchGesture;
- (UITapGestureRecognizer *)doubleTapGesture;

@end

NS_ASSUME_NONNULL_END
