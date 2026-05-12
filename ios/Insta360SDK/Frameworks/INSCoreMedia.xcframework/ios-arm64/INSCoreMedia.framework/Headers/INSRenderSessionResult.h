//
//  INSRenderSessionResult.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/29.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderSessionResultKeys.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSRenderSessionResult : NSObject

- (instancetype)init NS_UNAVAILABLE;

- (BOOL)hasKey:(INSRenderResultKey)key;

- (nullable id)getValueWithKey:(INSRenderResultKey)key;

@end

NS_ASSUME_NONNULL_END
