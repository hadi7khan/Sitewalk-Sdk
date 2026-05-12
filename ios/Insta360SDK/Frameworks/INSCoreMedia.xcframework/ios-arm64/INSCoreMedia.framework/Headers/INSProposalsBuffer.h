//
//  INSPanoEditorPropsals.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2024/1/17.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
//#import "Videoas"

NS_ASSUME_NONNULL_BEGIN

#pragma mark - INSProposalsBuffer


typedef NS_ENUM(NSInteger, INSProposalsType){
    INSProposalsTypeForward = 0,
    INSProposalsTypePanoEditor = 1,
};

@class INSTrackerSequence;
@interface INSProposalsBuffer : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) INSProposalsType proposalsType;


-(instancetype)init NS_UNAVAILABLE;

-(instancetype)initWithBuffer:(NSData*)buffer;

-(nullable NSData*) getBufferData;

/// @discussion 提供了一种将机外追踪数据（深度追踪，行进方向分析，多目标追踪）转换为INSProposalsBuffer对象的方法，内部会执行序列化的流程。
/// 即，使用这个方法生成的对象，你依然可以通过getBufferData获取序列化的二级制数据。
/// @param sequenceList 一类追踪的集合，行进方向和单个目标的深度追踪数据，不可以放到同一个数组中。之所以写为数组，是为了应对如多目标追踪中
/// @param videoName 视频标记
/// @param fps 原视频帧率
+(nullable INSProposalsBuffer *)proposalBufferWithTrackerSequenceList:(NSArray<INSTrackerSequence *> *)sequenceList videoName:(NSString *)videoName fps:(double)fps;

@end

NS_ASSUME_NONNULL_END
