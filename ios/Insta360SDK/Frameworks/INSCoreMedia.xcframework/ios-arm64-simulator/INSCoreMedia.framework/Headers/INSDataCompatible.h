//
//  INSDataCompatible.h
//  INSCoreMedia
//
//  Created by Moonstar on 2023/10/12.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>



NS_ASSUME_NONNULL_BEGIN

@interface INSDataCompatible : NSObject

/// @brief JsonDataConvert2Protobuf 数据兼容工具方方法，将旧的json数据转换成 protobuf 数据存储到新的路径下
/// @note  暂时仅支持大爆炸的数据 从旧数据转换出的和新生成的数据存在版本的区分
/// @note  转换会比较耗时，一方面需要把旧的数据转换成新的数据并写入，另外一方面需要 check 新的数据是否存在问题
/// @return YES/NO
-(BOOL)JsonDataConvert2Protobuf:(NSString *)srcJsonPath protbufPath:(NSString *)dstProtoPath;

/// @brief JsonDataConvert2Protobuf 数据兼容工具方方法 | 支持旧json数据在 st-et 时间段的trim 转换成 protobuf数据存储落盘
/// @note 暂时仅支持大爆炸的数据 因为st和et 不一定完全落在时间戳上 所以我们可能需要插值出head和tail
/// @param trimStartMs  开始时间
/// @param trimEndMs    结束时间
/// @param resetMapTime 时间戳是否基于trimStartMs重映射
/// @return YES/NO
-(BOOL)JsonDataConvert2Protobuf:(NSString *)srcJsonPath protbufPath:(NSString *)dstProtoPath trimStartMs:(double)trimStartMs trimEndMs:(double)trimEndMs resetMapTime:(BOOL)resetMapTime;


@end




NS_ASSUME_NONNULL_END
