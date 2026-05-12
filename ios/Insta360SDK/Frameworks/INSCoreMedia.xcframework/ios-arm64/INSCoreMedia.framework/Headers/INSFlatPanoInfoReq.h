//
//  INSInstaPanoInfoReq.h
//  INSCoreMedia
//
//  Created by Moonstar on 2023/12/16.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKMatrix4.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSFlatPanoInfoReq: NSObject

@property (nonatomic,assign) GLKMatrix4 flatPanoRotation;

@property (nonatomic,assign) float flatPanoRectRight;

@property (nonatomic,assign) float flatPanoRectLeft;

@property (nonatomic,assign) float flatPanoRectTop;

@property (nonatomic,assign) float flatPanoRectBottom;

@end

NS_ASSUME_NONNULL_END
