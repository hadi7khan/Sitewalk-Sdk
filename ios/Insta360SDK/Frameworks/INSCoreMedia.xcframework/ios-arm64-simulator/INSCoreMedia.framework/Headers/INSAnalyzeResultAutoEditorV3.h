//
//  INSAnalyzeResultAutoEditorV3.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/28.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSAnalyzeResultBase.h"
#import "INSAutoEditorV3.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzeResultAutoEditorV3 : INSAnalyzeResultBase

- (instancetype)init;
@property (nonatomic, readonly) INSAutoEditorV3MiddleResult *middleResult;

@end

NS_ASSUME_NONNULL_END
