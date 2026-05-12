//
//  FovTool.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2024/9/20.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef FovTool_h
#define FovTool_h
#import "INSProjectionInfo.h"
@interface FovTool : NSObject

+ (float)x2y:(float)whAspect xFov:(float)xFov;

+ (float)y2x:(float)whAspect yFov:(float)yFov;
 
+(void) assignEulerYZX:(INSProjectionInfo *) projectionInfo yaw:(float)yawInRadians pitchInRadians:(float)pitchInRadians roll:(float)rollRaiuds;

+ (double) convertToSrcTimeWith:(int)frameId fps:(double)fps;
@end
#endif /* FovTool_h */
