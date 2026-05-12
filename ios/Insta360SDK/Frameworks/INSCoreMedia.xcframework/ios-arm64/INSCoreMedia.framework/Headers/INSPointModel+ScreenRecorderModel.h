//
//  INSPointModel+ScreenRecorderModel.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/31.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSPointModel.h"
#import "INSScreenRecorderModel.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSPointModel (ScreenRecorderModel)

+ (INSPointModel *)pointModelWithScreenRecorderModel:(INSScreenRecorderModel *)screenRecorderModel;

@end

NS_ASSUME_NONNULL_END
