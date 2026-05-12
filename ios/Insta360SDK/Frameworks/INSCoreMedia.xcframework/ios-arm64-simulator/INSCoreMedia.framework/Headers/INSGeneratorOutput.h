//
//  INSOutputBase.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/10/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnimationRecorder.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSGeneratorOutput : NSObject
@property (nonatomic, strong) NSArray<INSAnimationRecorder *> *recorders;
@end

NS_ASSUME_NONNULL_END
