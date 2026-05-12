//
//  INSAnalyzeResultApeiBackEnd.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2025/1/14.
//  Copyright © 2025 insta360. All rights reserved.
//

#import "INSAnalyzeResultBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSApeiBackEndResult : NSObject

@property (nonatomic, nonnull, copy) NSString *performanceData;
@property (nonatomic, strong) NSDictionary<NSNumber *, NSNumber *> *similarityMap;

@end

@interface INSAnalyzeResultApeiBackEnd : INSAnalyzeResultBase

@property (nonatomic, readonly) INSApeiBackEndResult *result;

@end

NS_ASSUME_NONNULL_END
