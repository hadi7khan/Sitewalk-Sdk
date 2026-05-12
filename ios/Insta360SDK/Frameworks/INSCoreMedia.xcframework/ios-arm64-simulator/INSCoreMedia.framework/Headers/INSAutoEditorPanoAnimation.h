//
//  INSAutoPanoClipAnimation.h
//  INSCoreMedia
//
//  Created by pengwx on 2021/9/11.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAnimationRecorder.h"
#import "INSAutoEditorPanoWrapData.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAutoEditorPanoAnimationErrorCode) {
    INSAutoEditorPanoAnimationErrorCodeUnknown = 0,
    INSAutoEditorPanoAnimationErrorCodeEmptyFilm = -20001,
    INSAutoEditorPanoAnimationErrorCodeKeyNotFound = -20002,
};

@class INSAutoEditorPanoFilm;
@class INSAutoEditorPanoResult;
@class INSAutoEditorPanoClip;
@interface INSAutoEditorPanoAnimation : NSObject <INSPlugableAnimation,NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic,readonly) INSAutoEditorPanoClip *clip;
- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithClip:(INSAutoEditorPanoClip *)clip;
- (nullable NSError *)prepare;
- (nullable NSError *)loadWithMontage:(BOOL)montage;
- (BOOL)isInMontageMode;



- (instancetype)initWithAutoEditorPanoFilm:(INSAutoEditorPanoFilm *)film DEPRECATED_MSG_ATTRIBUTE("Use INSAutoEditorPanoGenerator initWithAutoEditorPanoFilm instead");



/// 获取所有clip信息
- (nullable INSAutoEditorPanoResult *)getAutoPanoResult DEPRECATED_MSG_ATTRIBUTE("Use INSAutoEditorPanoGenerator getAutoPanoResult instead");

/// 获取所有支持动画的clip_key，如果没有则返回nil
- (nullable NSArray <NSString *> *)getAllClipKeys DEPRECATED_MSG_ATTRIBUTE("One Animation for one clip, so the clip-keys is not useful any more.");

/// 决定配置哪段clip的动画
/// @param clipKey clip的key，与INSAutoEditorPanoResult中的结果要有对应，可以通过  getAllClipKeys  方法获取所有keys;
/// @param inMontageMode 如果需要montage片段的动画数据，则传入YES
- (nullable NSError *)loadAnimationWithClipKey:(INSAutoEditorPanoClipKey)clipKey inMontageMode:(BOOL)inMontageMode DEPRECATED_MSG_ATTRIBUTE("One Animation for one clip, so the clip-keys is not useful any more.");

- (INSAutoEditorPanoClipKey)currentClipKey DEPRECATED_MSG_ATTRIBUTE("One Animation for one clip, so the clip-keys is not useful any more.");

@end

NS_ASSUME_NONNULL_END
