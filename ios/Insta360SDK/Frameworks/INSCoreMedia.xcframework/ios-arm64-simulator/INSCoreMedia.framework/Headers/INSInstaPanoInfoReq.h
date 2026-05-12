//
//  INSInstaPanoInfoReq.h
//  INSCoreMedia
//
//  Created by Moonstar on 2023/12/16.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN


/// snapinfo的信息
@interface INSInstaPanoInfoReq: NSObject

@property (nonatomic,assign) float instaPanoRectRight;

@property (nonatomic,assign) float instaPanoRectLeft;

@property (nonatomic,assign) float instaPanoRectTop;

@property (nonatomic,assign) float instaPanoRectBottom;
@end

NS_ASSUME_NONNULL_END
