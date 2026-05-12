//
//  INSProjectionInfoOffset.h
//  INSCoreMedia
//
//  Created by apple on 2024/2/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSProjectionInfoOffset : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) double xFov;
@property (nonatomic) double yFov;// apei需求添加，apei返回的数据以yFov为准，用的是yFov
@property (nonatomic) double distance;
@property (nonatomic) double yaw;
@property (nonatomic) double pitch;
@property (nonatomic) double roll;
@property (nonatomic) double preRoll;

- (instancetype)initWithXFov:(double)xFov yFov:(double)yFov distance:(double)distance yaw:(double)yaw pitch:(double)pitch roll:(double)roll preRoll:(double)preRoll;

- (bool)hasScale;
- (bool)hasRotate;
- (bool)hasPreRoll;

- (void)resetxFov;
- (void)resetDistance;

- (BOOL)isEqual:(INSProjectionInfoOffset *)object;

/// **新增：支持加法运算**
- (INSProjectionInfoOffset *)addProjectionInfoOffset:(INSProjectionInfoOffset *)other;

/// **新增：打印所有属性值**
- (void)printInfo;

@end

NS_ASSUME_NONNULL_END
