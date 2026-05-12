//
//  INSMultipleConverterReq.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/8/7.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSMultipleConverter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMultipleConverterReq : NSObject
@property (nonatomic, strong) INSMultipleConverter *convert;
/// 是否在暂停情况，强制刷新动画数据，默认是true （兼容之前）
@property (nonatomic, assign) bool reflush;
@end

NS_ASSUME_NONNULL_END
