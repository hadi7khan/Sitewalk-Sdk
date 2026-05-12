//
//  INSAudioDelayDetector.h
//  INSCoreMedia
//
//  Created by ruiwen feng on 2024/10/8.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSAudioDelayDetectorResult : NSObject
@property (nonatomic, strong, nullable) NSError * error; // [当detectValue为INT_MIN时，error.code = 404404404]
@property (nonatomic, assign) int detectValue;
@end

@interface INSAudioDelayDetector : NSObject

/// 音频轨延迟探测【针对双音轨文件】
/// - Parameters:
///   - urlString: 文件地址
///   - maxDetectDurationMs: 最大音频探测长度
///   return 音频延迟值
+ (nonnull INSAudioDelayDetectorResult *)audioDelayDetectBy:(nonnull NSString *)urlString maxDetectDurationMs:(double)maxDetectDurationMs;

@end

NS_ASSUME_NONNULL_END
