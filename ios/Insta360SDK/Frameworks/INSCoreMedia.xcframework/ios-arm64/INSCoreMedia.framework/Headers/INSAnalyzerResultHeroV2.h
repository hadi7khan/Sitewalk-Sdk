//
//  Untitled.swift
//  INSCoreMedia
//
//  Created by insta360 on 2025/1/6.
//  Copyright © 2025 insta360. All rights reserved.
//

#import "INSAnalyzeResultBase.h"


NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzerResultHeroV2 : INSAnalyzeResultBase

- (instancetype)init;

// 埋点json
@property (nonatomic, nonnull, copy) NSString *reportString;

@end

NS_ASSUME_NONNULL_END
