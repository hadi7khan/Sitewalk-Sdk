//
//  INSAnalyzerResultHybridEdit.h
//  INSCoreMedia
//
//  Created by kangzai on 2025/03/23.
//  Copyright © 2025 insta360. All rights reserved.
//
#ifndef INSAnalyzerResultHybridEdit_h
#define INSAnalyzerResultHybridEdit_h
#import "INSAnalyzeResultBase.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSDoublePair : NSObject
@property (nonatomic, assign) double first;
@property (nonatomic, assign) double second;
@end

@interface INSSpeedSection : NSObject
@property (nonatomic, assign) int start;
@property (nonatomic, assign) int end;
@property (nonatomic, assign) float speed;
@end

@interface INSAnalyzeHybridEditInputInfo : NSObject
@property (nonatomic, assign) double trimStart;
@property (nonatomic, assign) double trimEnd;
@property (nonatomic, assign) int fileManStart;
@property (nonatomic, assign) int fileManEnd;
@end

@interface INSAnalyzeHybridEditSection : NSObject

@property(nonatomic, copy) NSString* sectionName;
@property(nonatomic) double startTime;
@property(nonatomic) double endTime;
@property(nonatomic) float fps;
@property(nonatomic) float score;
@property(nonatomic) int startID;
@property(nonatomic) int endID;
@property(nonatomic) int panoSectionID;
@property(nonatomic, copy) NSString* type;
@property(nonatomic, strong) NSArray<NSString*> *modules;
@property(nonatomic, strong) INSDoublePair *trimGaps;
@property(nonatomic, strong) INSDoublePair *expandGaps;
@property(nonatomic, copy) NSString* filterName;
@property(nonatomic) float origFps;
@property(nonatomic, strong) INSAnalyzeHybridEditInputInfo* inputInfo;
@property(nonatomic, copy) NSString* animationJsonName;

// 强卡点新增字段
@property(nonatomic) int offset;
@property(nonatomic, strong) NSArray<INSSpeedSection*> *panoInfoSpeed;  // 全景速度信息
@property(nonatomic, strong) NSArray<NSNumber*> *a2bInfo;  // A2B信息
@property(nonatomic) BOOL acclerateAvailable;  // 是否可加速
@property(nonatomic) int moveType;  // 运动类型
@property(nonatomic, strong) INSDoublePair *playRangeS;  // 播放范围
@property(nonatomic) BOOL trimAvailable;  // 是否可裁剪

@end

@interface INSClipSpeedInfo : NSObject
@property(nonatomic) double startTime;
@property(nonatomic) double endTime;
@property(nonatomic) double scale;
@property(nonatomic) double factor;
@end

@interface INSVideoAdjustInfo : NSObject
@property(nonatomic) int segmentIndex;
@property(nonatomic) double adjustStart;
@property(nonatomic) double adjustEnd;
@property(nonatomic, strong) NSArray<INSClipSpeedInfo*> *speedList;
@end

@interface INSAnalyzeHybridEditOutputMusic : NSObject

@property(nonatomic) double musicRepeatStartMs;
@property(nonatomic) double musicRepeatEndMs;
@property(nonatomic) double finalMusicStartTimeMs;
@property(nonatomic) double finalMusicEndTimeMs;
@property(nonatomic) int loopTime;
@property(nonatomic, strong) NSArray<INSVideoAdjustInfo*> *videoAdjustInfos;
@property(nonatomic, copy) NSString* musicID;
@property(nonatomic, copy) NSString* musicPath;
@property(nonatomic) int cutPointNum;

@end

@interface INSAnalyzerResultHybridEdit : INSAnalyzeResultBase

@property(nonatomic, strong) NSArray<INSAnalyzeHybridEditSection*> *sections;
@property(nonatomic, strong) INSAnalyzeHybridEditOutputMusic *musicOutput;
//全景运镜json文件路径, size与backEndDedupResult的size一致，如果一段视频对应多个section，他们的path都相同
@property(nonatomic, strong) NSArray<NSString*> *cameraInfos;
@property(nonatomic, readonly, copy) NSString *performanceJson;
@property(nonatomic) double musicTotalTimeInS;
@property(nonatomic) float maxOutputDuration;
@property(nonatomic) float dedupStrength;
@property(nonatomic) float curr_max_output_duration_allow_duplicate;
@end


NS_ASSUME_NONNULL_END

#endif /* INSAnalyzerResultHybridEdit_h */
