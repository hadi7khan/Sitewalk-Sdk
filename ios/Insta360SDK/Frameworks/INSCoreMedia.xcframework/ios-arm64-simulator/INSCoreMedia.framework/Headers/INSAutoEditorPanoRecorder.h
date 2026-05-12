//
//  INSAutoEditorPanoRecorder.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/8/29.
//  Copyright © 2022 insta360. All rights reserved.
//

#import "INSAnimationRecorder.h"
#import "INSAutoEditorPanoWrapData.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAutoEditorPanoRecorder : INSAnimationRecorder <NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) INSAutoEditorPanoClipKey clipKey;

@property (nonatomic) NSInteger internalMontageClipIndex;

@end

NS_ASSUME_NONNULL_END
