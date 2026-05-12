//
//  INSAnimationOfSwift.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/3/20.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSAnimationRecorder.h"
#ifndef INSAnimationOfSwift_h
#define INSAnimationOfSwift_h

@interface INSAnimationOfSwift : NSObject<INSPlugableAnimation>
@property (nonatomic, copy) INSProjectionInfo * (^callback)(INSMediaPos *);
//- (INSProjectionInfo *)fetchAnimatedProjection:(INSMediaPos *)mediaPos
@end


#endif /* INSAnimationOfSwift_h */
