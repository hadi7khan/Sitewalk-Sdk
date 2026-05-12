//
//  NSError+description.h
//  INSCoreMedia
//
//  Created by HFY on 2020/9/24.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface NSError (description)

+(NSError*)errorWithDomain:(NSString*)domain Code:(NSInteger)code description:(NSString*)description;

- (BOOL)isDomainEqualFcp;

- (BOOL)isDomainEqualBva;

@end

NS_ASSUME_NONNULL_END
