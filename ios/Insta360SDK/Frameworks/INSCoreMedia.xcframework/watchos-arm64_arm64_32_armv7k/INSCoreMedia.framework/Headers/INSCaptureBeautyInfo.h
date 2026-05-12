//
//  INSMediaCropWindow.h
//  INSCoreMedia
//
//  Created by kahn on 2018/9/4.
//  Copyright © 2018年 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN


@interface INSCaptureBeautyInfo : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) float skinCareStrength; // 美肤 0表示关 1 表示开 【后续 0-1 表示强度】

@property (nonatomic) float blemishRemovalStrength; // 去瑕 0表示关 1 表示开

- (instancetype)initWithSkinCareStrength:(float)skinCareStrength blemishRemovalStrength:(float)blemishRemovalStrength;

@end

NS_ASSUME_NONNULL_END
