//
//  Header.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/5/20.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef FcpDynamicStabConfigParamTool_h
#define FcpDynamicStabConfigParamTool_h

#import <Foundation/Foundation.h>
#import "INSStabilizer.h"

@interface FcpDynamicStabConfigParamTool : NSObject

+ (NSDictionary *)toJsonCompatibleDict:(INSStabilizerDynamicParam *)param;
+ (NSString*) toJsonString:(INSStabilizerDynamicParam *)param;
@end
#endif /* Header_h */
