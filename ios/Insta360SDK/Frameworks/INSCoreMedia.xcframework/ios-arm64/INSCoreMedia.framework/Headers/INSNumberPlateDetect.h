//
//  INSNumberPlateDetect.h
//  INSCoreMedia
//
//  Created by 胡康 on 2024/9/4.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSNumberPlateDetect_h
#define INSNumberPlateDetect_h

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"

@interface INSNumberPlateDetectResult : NSObject
@property (nonatomic ,readonly) CGRect rect;
@end

@interface INSNumberPlateDetect : NSObject

/// modelType       0: coreML;     1: MNN
- (instancetype) initWithModelPath:(NSArray<INSModelIDPath*>*) modelIDPathList modelType:(int)modelType;

//未检测到车牌返回nil
//检测到车牌返回4个double: left,top,width,height
- (NSArray<INSNumberPlateDetectResult*>*) run:(UIImage*)image;
- (void)setdebugCachePath:(nullable NSString*)cachePath;

@end

#endif /* INSNumberPlateDetect_h */
