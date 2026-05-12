//
//  INSVirtualGimbalReq.h
//  INSCoreMedia
//
//  Created by HFY on 2020/5/18.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSVirtualGimbalReq : NSObject

/// 是否激活(传入bool值, 用NSNumber是为了方便判断optional)
@property (nullable, nonatomic) NSNumber *enable;

/// 触发清理缓存(传入bool值, 用NSNumber是为了方便判断optional)
@property (nullable, nonatomic) NSNumber *triggerClearCache;

@end

NS_ASSUME_NONNULL_END
