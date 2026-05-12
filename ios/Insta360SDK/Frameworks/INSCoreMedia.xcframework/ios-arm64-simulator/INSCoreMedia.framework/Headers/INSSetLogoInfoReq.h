//
//  INSSetLogoInfoReq.h
//  INSCoreMedia
//
//  Created by Moonstar on 2023/8/28.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSImageAsset.h"

NS_ASSUME_NONNULL_BEGIN

///@brief LOGO 贴纸位置
typedef NS_ENUM(NSInteger, INSGLLogoPosition)
{
	INSGLLogoPositionDown,
	INSGLLogoPositionSide,
};


@interface INSSetLogoInfoReq: NSObject

@property (nonatomic) INSImageAsset* logoAsset;

@property (nonatomic) INSGLLogoPosition logoPosition;

@property (nonatomic) float logoSize;

@end

NS_ASSUME_NONNULL_END
