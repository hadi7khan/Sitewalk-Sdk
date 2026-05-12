//
//  INSMediaAAA+ExtraInfo.h
//  INSCoreMedia
//
//  Created by HFY on 2019/8/30.
//  Copyright © 2019 insta360. All rights reserved.
//

#import "INSMediaAAA.h"

NS_ASSUME_NONNULL_BEGIN
extern const int kExtraAaaDataFrameLen;

@interface INSMediaAAA (ExtraInfo)

- (nullable instancetype)initWithAAAInfo:(NSData*)aaaInfo;

@end

NS_ASSUME_NONNULL_END
