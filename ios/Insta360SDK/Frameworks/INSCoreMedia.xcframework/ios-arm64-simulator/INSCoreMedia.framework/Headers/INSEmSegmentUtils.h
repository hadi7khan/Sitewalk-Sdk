//
//  INSEmSegmentUtils.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/9/5.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSEmSerialData : NSObject

// 第一路emu文件信息
@property (nonatomic, copy) NSString *emuJsonString1;

// 第二路emu文件信息（5.7K第二路）
@property (nonatomic, nullable, copy) NSString *emuJsonString2;

// 是否只是单段，如果是，则emuJsonString1中直接是原第一路url字符串
//  同时emuJsonString2中是第二路url字符串（*均非json字符串*）
@property (nonatomic) bool isSingleSegment;

-(instancetype)init;

@end

@class INSEmSegment;
@interface INSEmSegmentUtils : NSObject

///see https://gitlab.insta360.com/rd/avlab/arvmedia/-/blob/bmg/doc/EmuJsonDefines.md
///在bmg C++ 一层，一个std::vector<ins::EmSegment>表示所有一路子片段信息。即如果是5.7k文件，这里应该是其中一个鱼眼的子文件序列信息，即整个5.7k应该有两组std::vector<ins::EmSegment>
///在OC这一层，一个INSEmSegment 代表一个子片段信息，如果是5.7k，其左右鱼眼两个url放在了一个INSEmSegment中，所以一个NSArray<INSEmSegment*>数组对象，就已经包含了循环录影的所有信息
///如 一个循环录影有5个子片段，全景5.7K分辨率，则
///C++层，std::vector<ins::EmSegment>有五个元素，std::vector<std::vector<ins::EmSegment>> 有两个元素
///OC层，INSEmSegment.urls有两个元素，NSArray<INSEmSegment*>有五个元素

///@param emSegments 循环录影文件信息
///@return 单路文件的循环录影 Json 字符串，如果是5.7K文件，需要两个EmuJson来表示，但是只有一个INSEmSegment
+ (nullable INSEmSerialData *)serialDataWithEmSegments:(NSArray<INSEmSegment*> *)emSegments;

+ (nullable NSArray<INSEmSegment*> *)emSegmentsWithSerialData:(INSEmSerialData *)serialData;

@end

NS_ASSUME_NONNULL_END
