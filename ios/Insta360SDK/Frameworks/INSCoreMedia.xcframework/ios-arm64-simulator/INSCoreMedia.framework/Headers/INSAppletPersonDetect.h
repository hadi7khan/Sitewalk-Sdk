//
//  INSAppletPersonDetect.h
//  INSCoreMedia
//
//  Created by FrozenAil on 2023/9/11.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"
@class INSPlayerImage;

@interface INSAppletPersonDetect : NSObject

@property (nonatomic) int width;

@property (nonatomic) int height;

/// init
/// - Parameters:
///   - width: 视频原始宽度
///   - height: 视频原始高度
- (instancetype) initWithWidth:(int)width Height:(int)height modelIDPathList:(nonnull NSArray<INSModelIDPath*>*)modelIDPathList;

/// 获取人体框二维数组
/// - Parameter playerImages: INSPlayerImage
- (NSArray<NSArray<NSValue *> *> *) getPersonDetectRect:(NSArray<INSPlayerImage*>*)playerImages;

/// 获取人体框二维数组
/// - Parameters:
///   - playerImages: INSPlayerImage
///   - minSize:  返回的人体框最小面积，例如传入 0.1 会剔除小于视频面积 10% 的框
- (NSArray<NSArray<NSValue *> *> *) getPersonDetectRect:(NSArray<INSPlayerImage*>*)playerImages minSize:(double)minSize;

@end


