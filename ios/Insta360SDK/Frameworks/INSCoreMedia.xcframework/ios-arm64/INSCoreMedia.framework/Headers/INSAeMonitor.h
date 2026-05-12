//
//  INSAeMonitor.m
//  INSCoreMedia
//
//  Created by insta360 on 2025/7/21.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSAeMonitor_h
#define INSAeMonitor_h

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, INSAeState){
    INSAeStateOk = 0,
    INSAeStateInvalidParam = 1,
    INSAeStateUnSupport = 2,
};

@interface INSAeMonitor : NSObject

+ (INSAeState)validateAeState:(int)aeState;

+ (INSAeState)ValidateStaticData:(NSData*)data;

@end


#endif /* INSCommitChecker_h */
