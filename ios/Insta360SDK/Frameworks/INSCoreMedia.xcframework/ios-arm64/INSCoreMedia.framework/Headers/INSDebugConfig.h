//
//  INSDebugConfig.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2024/12/26.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSDebugConfig_h
#define INSDebugConfig_h
#import <Foundation/Foundation.h>

@interface INSDebugConfig : NSObject
@property (nonatomic, assign) bool saveFrame;
@property (nonatomic, copy) NSString * saveFrameDir;
@property (nonatomic, copy) NSString * inputFrameDir;
@end

@interface INSAlgoRenderConfig : NSObject
@property (nonatomic, assign) bool isStitchedImage;//是否已经拼接好。云素材1m流就是拼接好的

@end

#endif /* INSDebugConfig_h */
