//
//  INSGyroFilterRecorder.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/2/15.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <INSCoreMedia/INSCoreMedia.h>

NS_ASSUME_NONNULL_BEGIN
/// 内部已经被防抖平滑了，不需要进一步平滑，因此子类化一个 INSScreenRecorder
@interface INSGyroFilterRecorder : INSScreenRecorder

@end

NS_ASSUME_NONNULL_END
