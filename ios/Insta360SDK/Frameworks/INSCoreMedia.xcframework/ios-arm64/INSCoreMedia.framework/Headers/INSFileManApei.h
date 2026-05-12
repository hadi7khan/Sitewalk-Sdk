//
//  INSFileManApei.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2025/8/27.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSFileManApei_h
#define INSFileManApei_h
#import "INSFileMan.h"

@interface INSFileManApei : INSFileMan
- (NSString *)getApeiCacheInfos:(NSString *)rootPath
                      trimStart:(double)trimStart
                        trimEnd:(double)trimEnd;

- (NSString *)getApeiCachePath:(NSString *)rootPath
                      trimStart:(double)trimStart
                        trimEnd:(double)trimEnd;

@end

#endif /* INSFileManApei_h */
