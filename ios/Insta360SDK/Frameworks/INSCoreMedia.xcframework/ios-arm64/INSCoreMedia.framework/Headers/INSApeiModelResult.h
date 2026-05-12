//
//  NSObject+INSApeiModelResult.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2024/12/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

@interface INSApeiModelResult : NSObject

@property (nonatomic, assign) NSInteger labels;
@property (nonatomic, assign) float scores;
@property (nonatomic, assign) float viewScores;
@property (nonatomic, strong) NSArray<NSNumber *> *attrs;  // 数字数组
@property (nonatomic, strong) NSArray<NSNumber *> *sfovs;  // 数字数组

- (instancetype)initWithLabels:(NSInteger)labels
                        scores:(float)scores
                    viewScores:(float)viewScores
                         attrs:(NSArray<NSNumber *> *)attrs
                        sfovs:(NSArray<NSNumber *> *)sfovs;

@end
