//
//  INSRenderSessionRequest.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/29.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderSessionRequestKeys.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM (NSUInteger, INSRenderSessionRequestType) {
    INSRenderSessionRequestTypeNormal = 0,
    INSRenderSessionRequestTypeComposite = 1,
};

typedef NS_ENUM (NSInteger, INSRenderSessionRequestError) {
    INSRenderSessionRequestErrorRequestNil = -1001,
    INSRenderSessionRequestErrorValueTypeNotMatch = -1002,
    INSRenderSessionRequestErrorNotSupportYet = -1003,
};

@interface INSRenderSessionRequest : NSObject

@property (nonatomic, readonly) INSRenderSessionRequestType type;

@property (nonatomic, strong, nullable) INSRenderSessionRequest *subRequest;

+ (instancetype)requestWithType:(INSRenderSessionRequestType)type;

- (instancetype)init NS_UNAVAILABLE;

- (nullable NSError *)setRenderRequest:(INSRenderRequestKey)key value:(id)value;


@end

NS_ASSUME_NONNULL_END
