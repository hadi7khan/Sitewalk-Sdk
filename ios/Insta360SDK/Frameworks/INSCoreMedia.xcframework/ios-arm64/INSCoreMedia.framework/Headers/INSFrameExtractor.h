//
//  INSSparseFrameExtractor.h
//  TestRender
//
//  Created by tianbao wang on 2025/2/10.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSFrameExtractor_h
#define INSFrameExtractor_h


#import "INSExtractorParam.h"
#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN


@interface INSFrameExtractor : NSObject

- (instancetype)initWithConfig:(INSExtractorParam *)param;

- (IndexedFrameImage * _Nullable)stepNextFrame;

- (NSError * _Nullable)seekWithTimeMs:(double)srcTimeMs accurate:(BOOL)accurate;

- (void) run;

- (void)interrupt;

- (NSString *) getPerformance;

@end

NS_ASSUME_NONNULL_END
#endif /* INSSparseFrameExtractor_h */
