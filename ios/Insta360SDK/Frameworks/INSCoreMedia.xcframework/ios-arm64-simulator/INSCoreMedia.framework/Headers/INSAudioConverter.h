//
//  INSAudioConverter.h
//  INSCoreMedia
//
//  Created by dml on 2022/11/4.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

@interface INSAudioConverterConfig : NSObject

@property (nonatomic, copy) NSString * inputPath;
@property (nonatomic, copy) NSString * outputPath;

@property (nonatomic) int sampleRate; // 采样率
@property (nonatomic) int channels;   // 声道数

/*
    The duration of the output file(in seconds). If it is a negative number, keep the duration of the original file;
     otherwise, generate the file according to this duration value (if it is less than the duration of the original file, it will be truncated;
     if it is greater than the duration of the original file, the original file will be added repeatedly until the duration requirement is met)
*/

@property (nonatomic) double duration;

@end

@class INSAudioConverter;
@protocol INSAudioConverterDelegate <NSObject>

@optional
- (void)audioConverterProgress:(INSAudioConverter*)audioConverter progress:(double)progress;
@end

@interface INSAudioConverter : NSObject

@property (nonatomic, weak) id<INSAudioConverterDelegate> delegate;

+(BOOL)process:(NSString*)inputPath to:(NSString*)outputPath;

+(BOOL)process:(INSAudioConverterConfig*)config;

+(BOOL)wavClipping:(NSString*)oriWavPath startTimeS:(double)startTimeS endTimeS:(double)endTimeS outputWavPath:(NSString*)outputWavPath;

@end



