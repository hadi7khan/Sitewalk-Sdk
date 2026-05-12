//
//  INSDebugController.hpp
//  INSCoreMedia
//
//  Created by insta360 on 2025/4/29.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSDebugController_h
#define INSDebugController_h

#import <Foundation/Foundation.h>
#import "INSAnalyzeConfigBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSDebugController : NSObject

//singleton
+ (instancetype)shared;

- (nullable instancetype)init ;
- (void)setJsonPath:(NSString *)path;
- (NSDictionary<NSString *, NSNumber *> *)queryBool:(INSAnalyzeAlgoType)type;
- (bool)queryBoolValue:(INSAnalyzeAlgoType)type key:(NSString*)key defaultValue:(bool)defaultValue;
- (NSDictionary<NSString *, NSString *> *)queryString:(INSAnalyzeAlgoType)type;
- (void)setDebugOptions:(NSString*)debugOptions BoolResult:(Boolean)res WithAlgoType:(INSAnalyzeAlgoType)type;
- (void)setDebugOptions:(NSString*)debugOptions StrResult:(NSString*)res WithAlgoType:(INSAnalyzeAlgoType)type;
- (void)saveJsonFile;
- (void)loadJson;
- (NSString *)getConfigMapJsonStr;

@end

NS_ASSUME_NONNULL_END

#endif /* INSDebugController_hpp */
