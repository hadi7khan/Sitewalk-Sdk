//
//  INSAnalyzeDataSourceDelegate.h
//  INSCoreMedia
//
//  Created by iiicp on 2025/5/10.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSAnalyzeDataSourceDelegate_h
#define INSAnalyzeDataSourceDelegate_h

#import <Foundation/Foundation.h>
#import "INSMediaPos.h"
NS_ASSUME_NONNULL_BEGIN

@class INSAnalyzeDataSourceBase;
@class INSAnalyzeRunner;
@protocol INSAnalyzeDataSource <NSObject>
@optional
- (nullable INSAnalyzeDataSourceBase *)analyzeRunner:(INSAnalyzeRunner*)runner mediaPos:(INSMediaPos *)pos;
@end

NS_ASSUME_NONNULL_END

#endif /* INSAnalyzeDataSourceDelegate_h */
