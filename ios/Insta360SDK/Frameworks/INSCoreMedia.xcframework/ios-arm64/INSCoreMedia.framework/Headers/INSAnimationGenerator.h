//
//  INSAnalyzeAnimationGenerator.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/10/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSGeneratorInput.h"
#import "INSGeneratorOutput.h"
NS_ASSUME_NONNULL_BEGIN


/// @brief 根据input，来生成animation
@interface INSAnimationGenerator : NSObject

/// @brief 提供一个相对document目录为跟的相对路径
- (void)generate:(INSGeneratorInput *)input
      completion:(void (^)(INSGeneratorOutput * _Nullable output, NSError * _Nullable error))completion;

@end

NS_ASSUME_NONNULL_END
