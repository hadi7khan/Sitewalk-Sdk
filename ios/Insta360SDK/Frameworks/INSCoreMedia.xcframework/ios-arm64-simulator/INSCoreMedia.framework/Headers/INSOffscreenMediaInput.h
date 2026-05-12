//
//  INSOffscreenMediaInput.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/7/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSSampleGroup;
@interface INSOffscreenMediaInput : NSObject

- (void)putSample:(INSSampleGroup *)sample;

@end

NS_ASSUME_NONNULL_END
