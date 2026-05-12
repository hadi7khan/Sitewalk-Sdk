//
//  INSInstaCameraInput.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2024/11/5.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSInstaCameraVideoDataType) {
    INSInstaCameraVideoDataTypeSingle = 1,
    INSInstaCameraVideoDataTypeDualLeft = 2,
    INSInstaCameraVideoDataTypeDualRight = 3
};

@interface INSInstaCameraInput : NSObject

/// 在session start之后才会处理音频和视频数据
- (void)onVideoData:(NSData *)data type:(INSInstaCameraVideoDataType)type timestampMs:(int64_t)timestampMs;
- (void)onAudioData:(NSData *)data timestampMs:(int64_t)timestampMs;

/// 为了更好的防抖效果，推荐在session start之前就提供防抖数据
- (void)onExposureData:(NSData *)data timestampMs:(int64_t)timestampMs;
- (void)onGyroData:(NSData *)data timestampMs:(int64_t)timestampMs;
- (void)onVirtualGimbalData:(NSData *)data timestampMs:(int64_t)timestampMs;
- (void)onAECloudData:(NSData *)data timestampMs:(int64_t)timestampMs;

@end

NS_ASSUME_NONNULL_END
