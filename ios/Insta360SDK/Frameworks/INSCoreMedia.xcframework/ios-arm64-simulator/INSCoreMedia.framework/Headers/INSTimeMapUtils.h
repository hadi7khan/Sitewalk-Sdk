//
//  INSTimeMapUtils.h
//  INSCoreMedia
//
//  Created by 封睿文 on 2025/6/30.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSTimeMapUtils : NSObject

/**
 * @brief 计算调速后的媒体时长（支持曲线/常规变速）
 * @param startSrcTimeMs 源起始时间（毫秒）
 * @param endSrcTimeMs 源结束时间（毫秒）
 * @param startFactor 起始速度倒数（>0）
 * @param endFactor 结束速度倒数（>0）
 * @return 媒体时长（毫秒），失败返回-1
 */
+ (double)computeMediaDurationWithStartSrcTime:(double)startSrcTimeMs
                                   endSrcTime:(double)endSrcTimeMs
                                  startFactor:(double)startFactor
                                    endFactor:(double)endFactor;

/**
 * @brief 计算生成指定媒体时长所需的源时长
 * @param mediaDurationMs 目标媒体时长（毫秒）
 * @param startFactor 起始速度倒数（>0）
 * @param endFactor 结束速度倒数（>0）
 * @return 需要的源时长（毫秒），失败返回-1
 */
+ (double)computeSrcDurationWithMediaDuration:(double)mediaDurationMs
                                 startFactor:(double)startFactor
                                   endFactor:(double)endFactor;

/**
 * @brief 将源时间映射到媒体时间
 * @param startSrcTimeMs 源起始时间（毫秒）
 * @param endSrcTimeMs 源结束时间（毫秒）
 * @param startFactor 起始速度倒数（>0）
 * @param endFactor 结束速度倒数（>0）
 * @param srcTimeMs 要映射的源时间（需在[startSrcTimeMs, endSrcTimeMs]范围内）
 * @return 映射后的媒体时间（毫秒），失败返回-1
 */
+ (double)mapSrcTimeToMediaTimeWithStartSrcTime:(double)startSrcTimeMs
                                    endSrcTime:(double)endSrcTimeMs
                                   startFactor:(double)startFactor
                                     endFactor:(double)endFactor
                                     srcTimeMs:(double)srcTimeMs;

/**
 * @brief 将媒体时间映射回源时间
 * @param startSrcTimeMs 源起始时间（毫秒）
 * @param endSrcTimeMs 源结束时间（毫秒）
 * @param startFactor 起始速度倒数（>0）
 * @param endFactor 结束速度倒数（>0）
 * @param mediaTimeMs 要映射的媒体时间（需在[0, mediaDurationMs]范围内）
 * @return 映射后的源时间（毫秒），失败返回-1
 */
+ (double)mapMediaTimeToSrcTimeWithStartSrcTime:(double)startSrcTimeMs
                                    endSrcTime:(double)endSrcTimeMs
                                   startFactor:(double)startFactor
                                     endFactor:(double)endFactor
                                  mediaTimeMs:(double)mediaTimeMs;

/**
 * @brief 获取指定源时间点的速度倒数
 * @param startSrcTimeMs 源起始时间（毫秒）
 * @param endSrcTimeMs 源结束时间（毫秒）
 * @param startFactor 起始速度倒数（>0）
 * @param endFactor 结束速度倒数（>0）
 * @param srcTimeMs 查询时间点（需在[startSrcTimeMs, endSrcTimeMs]范围内）
 * @return 速度倒数（>0），失败返回-1
 */
+ (double)getFactorAtSrcTimeWithStartSrcTime:(double)startSrcTimeMs
                                 endSrcTime:(double)endSrcTimeMs
                                startFactor:(double)startFactor
                                  endFactor:(double)endFactor
                                  srcTimeMs:(double)srcTimeMs;

@end

NS_ASSUME_NONNULL_END
