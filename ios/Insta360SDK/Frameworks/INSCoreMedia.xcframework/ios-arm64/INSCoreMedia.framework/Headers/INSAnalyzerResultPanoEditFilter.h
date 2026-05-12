//
//  INSAnalyzerResultPanoEditFilter.h
//  INSCoreMedia
//
//  Created by kangzai on 2025/03/23.
//  Copyright © 2025 insta360. All rights reserved.
//
#ifndef INSAnalyzerResultPanoEditFilter_h
#define INSAnalyzerResultPanoEditFilter_h
#import "INSAnalyzeResultBase.h"
#import "INSAutoPanoCutFilter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzerResultPanoEditFilter : INSAnalyzeResultBase

// filterResKit是通过下面两个值组装得到
@property(nonatomic,nonnull) INSAutoPanoCutFilterResKit* filterResKit;

@property(nonatomic,nonnull) NSMutableArray<INSAutoPanoCutFilterResult*>* res;
@property(nonatomic) int code;

@end


NS_ASSUME_NONNULL_END

#endif /* INSAnalyzerResultPanoEditFilter_h */
