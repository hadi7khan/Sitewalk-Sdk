//
//  INSAnalyzerResultPanoEditFront.h
//  INSCoreMedia
//
//  Created by kangzai on 2025/03/22.
//  Copyright © 2025 insta360. All rights reserved.
//
#ifndef INSAnalyzerResultPanoEditFront_h
#define INSAnalyzerResultPanoEditFront_h
#import "INSAnalyzeResultBase.h"


NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzerResultPanoEditFront : INSAnalyzeResultBase

@property (nonatomic, readonly, copy) NSString *forwardDataPath;
@property (nonatomic, readonly, copy) NSString *editorDataPath;
@property (nonatomic, readonly, copy) NSString *apeiDataPath;

@end

NS_ASSUME_NONNULL_END

#endif /* INSAnalyzerResultPanoEditFront_h */
