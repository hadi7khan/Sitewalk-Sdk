//
//  INSAudioWaveform.h
//  INSCoreMedia
//
//  Created by Jormungand on 2023/1/16.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSAudioWaveform : NSObject

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithUrl:(NSString*)url samplePerSecond:(int)samplePerSecond isMid:(BOOL)isMid;
/// @brief 传入url以及每秒采样的点个数，设置输出为各声道取均值，或设置需要输出的声道数输出各声道数据
/// @param url 传入需要处理的音频文件url
/// @param samplePerSecond 按每秒需要多少个采样点传入，默认10
/// @param isMid 设置是否输出为各声道的均值，设为false时根据设置的声道数输出各声道
/// @param channelNums isMid为false时，需要设置输出的声道数，默认1
-(instancetype)initWithUrl:(NSString*)url samplePerSecond:(int)samplePerSecond isMid:(BOOL)isMid channelNums:(int)channelNums;

/// @brief 处理素材，处理之后可以通过两个Get函数获取相关信息
-(NSError*)Filter;

/// @return 获取采样数
-(NSNumber*)GetOutSampleNums;

/// @return 二维数组，元素类型为 float，
///         二维数组的行数与声道数量对应
///         二维数组的列数与采样数量对应
-(NSArray*)GetOutData;

@end

NS_ASSUME_NONNULL_END
