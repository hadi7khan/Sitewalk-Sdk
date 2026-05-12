#ifndef INSApeiCyclingAlgoResult_h
#define INSApeiCyclingAlgoResult_h
#import "INSAnalyzeResultBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSApeiCyclingAlgoResult : INSAnalyzeResultBase

@property (nonatomic, readonly, copy) NSString *performanceJson;
@property (nonatomic, readonly) bool isCycling;
@end

NS_ASSUME_NONNULL_END

#endif /* INSApeiCyclingAlgoResult_h */
