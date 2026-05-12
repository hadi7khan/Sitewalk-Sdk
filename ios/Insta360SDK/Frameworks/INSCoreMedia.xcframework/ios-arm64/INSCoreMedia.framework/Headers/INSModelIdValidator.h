//
//  INSModelIdValidator.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/3/3.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSModelIdValidator_h
#define INSModelIdValidator_h
#import "INSSceneModelMap.h"
@interface INSModelIdValidator: NSObject

+ (NSArray<NSString*> *) validCheck:(NSArray<INSModelIDPath*> *) models;

@end

#endif /* INSModelIdValidator_h */
