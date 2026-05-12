//
//  INSMetalFilter.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/4.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

//typedef NS_ENUM(NSInteger, INSMetalFilterType) {
//    // Sharpness
//    INSMetalFilterTypeSharpness,
//    // Color Adjustment
//    INSMetalFilterTypeUnderWater,
//    INSMetalFilterTypeColorPlus,
//    INSMetalFilterTypeCartoon,
//    // Blur
//    INSMetalFilterTypeBlurBackground,
//    INSMetalFilterTypeGaussianBlur,
//    INSMetalFilterTypeRadialBlur,
//};


@interface INSMetalFilter : NSObject

@property (nonatomic, readonly, copy) NSString *name;

@property (nonatomic, readonly, copy) NSString *nickName;

- (instancetype)initWithName:(NSString *)name;

@end

NS_ASSUME_NONNULL_END
