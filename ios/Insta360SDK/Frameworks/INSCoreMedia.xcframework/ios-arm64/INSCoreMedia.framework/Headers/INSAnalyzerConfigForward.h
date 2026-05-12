//
//  INSAnalyzerConfigForward.h
//  INSCoreMedia
//
//  Created by insta360 on 2025/1/5.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSAnalyzeConfigBase.h"
#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSAutoEditorV3.h"


@class INSExtraGyroData;

@interface INSAnalyzerForwardInfo : NSObject

@property (nonatomic)INSAnalyzeRenderInfo* renderInfo;

@property (nonatomic, strong) NSArray<NSString*>* urls;

@property(nonatomic, copy) NSString* outputJsonPath;
// 防抖数据
@property(nonatomic) INSExtraGyroData* extraGyroData;

// 原始视频的fps, 默认为30.00
@property (nonatomic) double fps;

@property (nonatomic) int frameWidth;

@property (nonatomic) int frameHeight;

@property (nonatomic) double duration_ms;

//默认为NO，设置为YES算法更精确
@property (nonatomic) BOOL setMask;

//是否要求算法内部作walk步态检测
@property (nonatomic) BOOL doWalkingDetect;

@property (nonatomic) BOOL visualDebug;

// 输入是否是2:1全景图，主要用于云存储1M码流分析，默认false
@property (nonatomic) BOOL isPanoStitch;

// 全景输入图的宽高
@property (nonatomic) int panoWidth;

@property (nonatomic) int panoHeight;

@property (nonatomic) double firstTimeStamp;
// 设置为true 走并行分析
@property (nonatomic) BOOL fastSwitch;

@property (nonatomic) float trimStartTime;

@property (nonatomic) float trimEndTime;

@property (nonatomic) BOOL isTrim;

@property (nonatomic) BOOL isTimeShiftOrTimeLapse;

@end


@interface INSAnalyzerConfigForward : INSAnalyzeConfigBase

@property (nonatomic, strong) INSAnalyzerForwardInfo* forwardInfo;

- (instancetype)init;

+ (NSString*) getOutputJsonPath:(NSString*) rootPath;

@end
