//
//  INSApeiFrontendAlgoResult.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/1/14.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSApeiFrontendAlgoResult_h
#define INSApeiFrontendAlgoResult_h
#import "INSAnalyzeResultBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSApeiFrontendAlgoResult : INSAnalyzeResultBase

@property (nonatomic, readonly, copy) NSString *performanceJson;

@end

NS_ASSUME_NONNULL_END

#endif /* INSApeiFrontendAlgoResult_h */
