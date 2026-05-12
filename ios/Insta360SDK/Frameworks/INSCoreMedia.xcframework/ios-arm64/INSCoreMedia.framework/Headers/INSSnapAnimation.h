//
//  INSSnapAnimation.h
//  INSCoreMedia
//
//  Created by Moonstar on 2024/3/21.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnimationRecorder.h"


 /// #解析Snap产生的protobuf ,生成一个record给App
///  #继承自一个INSPlugableAnimation 保证能加入到AnimationRecorder

NS_ASSUME_NONNULL_BEGIN



@class INSAnimationRecorder;
@interface INSSnapAnimation : NSObject<NSSecureCoding, NSCopying, INSPlugableAnimation>

@property (nonatomic) NSData* protobuf_data;

@property (nonatomic,strong) INSAnimationRecorder *recorder;

@property (nonatomic) double startTimeMs;

@property (nonatomic) double endTimeMs;

-(instancetype)init NS_UNAVAILABLE;

/// 使用一个protobuf 构造一个INSSnapAnimation
-(instancetype)initWithProtobuf:(NSData*)protobuf;

/// 返回给App一个AnimationRecord
-(nullable INSAnimationRecorder *)getRecorder;


@end

NS_ASSUME_NONNULL_END
