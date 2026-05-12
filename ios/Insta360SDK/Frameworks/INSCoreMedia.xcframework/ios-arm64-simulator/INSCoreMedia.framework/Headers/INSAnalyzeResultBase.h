//
//  INSAnalyzeResultBase.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/28.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnalyzeConfigBase.h"


NS_ASSUME_NONNULL_BEGIN


@interface INSAnalyzeResultBase : NSObject

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithAnalyzeAlgoType:(INSAnalyzeAlgoType)type;
@property (nonatomic, readonly) INSAnalyzeAlgoType type;

@end

NS_ASSUME_NONNULL_END
