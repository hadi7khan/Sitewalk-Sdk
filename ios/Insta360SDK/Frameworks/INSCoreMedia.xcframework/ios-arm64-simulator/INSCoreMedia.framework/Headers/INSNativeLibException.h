//
//  INSNativeLibException.h
//  INSCoreMedia
//
//  Created by Yngwie Pang on 2024/3/30.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSNativeLibException_h
#define INSNativeLibException_h

#import <Foundation/Foundation.h>

@interface INSNativeLibException : NSObject

+ (void)registerExceptionCallback:(void(^)(uint32_t status, NSString *funcName, NSString *message, NSString *fileName, int line))block;
+ (void)unregisterExceptionCallback;

+ (BOOL)ignoreExceptions:(NSString*)funcName status:(uint32_t) status;
+ (BOOL)hitExceptions:(NSString*)funcName status:(uint32_t) status;

@end

#endif /* INSNativeLibException_h */
