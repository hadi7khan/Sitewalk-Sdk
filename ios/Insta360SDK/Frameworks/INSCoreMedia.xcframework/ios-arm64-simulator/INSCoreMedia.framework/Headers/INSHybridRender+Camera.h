//
//  INSHybridRender+Camera.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/19.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSHybridRender.h"
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSHybridRender (Camera)

- (BOOL)moveScreenFromPt:(GLKVector2)fromPt toPt:(GLKVector2)toPt;

@end

NS_ASSUME_NONNULL_END
