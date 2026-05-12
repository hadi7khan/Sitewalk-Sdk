//
//  INSPointModel+LookHerePoint.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/7/31.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSPointModel.h"
#import "INSLookHerePoint.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSPointModel (LookHerePoint)

+ (INSPointModel *)pointModelWithLookHerePoint:(INSLookHerePoint *)lookHerePoint;

@end

NS_ASSUME_NONNULL_END
