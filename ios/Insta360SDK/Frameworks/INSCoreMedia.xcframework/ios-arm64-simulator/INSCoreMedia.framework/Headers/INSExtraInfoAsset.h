//
//  INSExtraInfoAsset.h
//  INSCoreMedia
//
//  Created by 那强 on 2024/6/28.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAsset.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSExtraInfoAssetErrorCode){
    INSExtraInfoAssetErrorCodeSuccess = 0,
    INSExtraInfoAssetErrorCodeParserError = -1001,
};

@interface INSExtraInfoAsset : INSAsset

- (instancetype)init NS_UNAVAILABLE;

/// 生成asset对象，但是只有文件尾信息，没有视频相关信息
/// - Parameters:
///   - data: ExtraInfo Data或 ExtraMetadata data
///   - hasHeadInfo: 上面data中是否存在文件的头部信息。这个需要看你data的来源，如果是通过ExtraMetadata序列化来的，那么传false
- (instancetype)initWithData:(NSData *)data hasHeadInfo:(BOOL)hasHeadInfo;


/// 等价于 [self initWithData:data hasHeadInfo:false]
- (instancetype)initWithData:(NSData *)data;


- (nullable NSError *)open;

@end

NS_ASSUME_NONNULL_END
