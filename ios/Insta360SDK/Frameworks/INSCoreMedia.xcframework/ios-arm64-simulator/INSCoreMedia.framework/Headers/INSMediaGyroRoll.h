//
//  INSMediaGyroRoll.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/9/20.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 根据陀螺仪数据计算出来的某一时刻的倾斜角，算法提供的对陀螺仪的二次计算
@interface INSMediaGyroRoll : NSObject<NSCopying, NSMutableCopying, NSSecureCoding>

/// 时间戳，ms， 和
@property (nonatomic) double timestampMs;

/// 弧度
@property (nonatomic) double rollAngleRadians;

@end

NS_ASSUME_NONNULL_END
