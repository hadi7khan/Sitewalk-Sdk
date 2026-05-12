//
//  INSAnalyzeDelegate.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/28.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnalyzeResultBase.h"

NS_ASSUME_NONNULL_BEGIN



@class INSAnalyzeRunner;
@protocol INSAnalyzeDelegate <NSObject>
- (void) analyzeRunner:(INSAnalyzeRunner*)runner progress:(double)progress;
- (void) analyzeRunner:(INSAnalyzeRunner*)runner error:(NSError*)error;
- (void) analyzeRunner:(INSAnalyzeRunner*)runner cancelWithResult:(INSAnalyzeResultBase* )result;
- (void) analyzeRunner:(INSAnalyzeRunner*)runner finishWithResult:(INSAnalyzeResultBase* )result;
- (void) analyzeRunner:(INSAnalyzeRunner*)runner performanceJson:(NSString*)jsonString;
@end



NS_ASSUME_NONNULL_END
