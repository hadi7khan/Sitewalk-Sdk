//
//  INSAnalyzeResultAutoEditorV3.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/28.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSAnalyzeResultBase.h"


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAutoEditorV35StrategyType) {
    INSAutoEditorStrategyTypeNone = 0,
    INSAutoEditorStrategyTypeFlashbackStory = 2,
    INSAutoEditorStrategyTypeStory = 3,
};

typedef NS_ENUM(NSInteger, INSAutoEditorV35SectionType) {
    INSAutoEditorV35SectionTypeVideo = 0,
    INSAutoEditorV35SectionTypeImage = 1,
};

typedef NS_ENUM(NSInteger, INSAutoEditorV35MemoryType) {
    INSAutoEditorV35RunChildSuccess = 1,
    INSAutoEditorV35RunChildFailed = 2,
    INSAutoEditorV35RunNormalSuccess = 3,
    INSAutoEditorV35RunNormalFailed = 4,
};

@interface INSAnalyzeAutoEditorV35Section : NSObject

@property(nonatomic) double startTime;

@property(nonatomic) double endTime;

@property(nonatomic, copy) NSString* sectionName;

@property(nonatomic) NSString* videoStem;

@property(nonatomic) int startID;

@property(nonatomic) int endID;

@property(nonatomic) float fps;

@property(nonatomic) float score;

@property(nonatomic) NSString* videoGroupScene;

@property(nonatomic) INSAutoEditorV35SectionType sectionType;

@property(nonatomic) float imageDuration;

@property(nonatomic) float bestTimeStamp; // livephoto需求，当前section中得分最高的帧对应的时间戳

@end

@interface INSAnalyzeResultAutoEditorV35 : INSAnalyzeResultBase
// V35算法分析的片段,auxsection在前,section在后
@property(nonatomic) NSArray<INSAnalyzeAutoEditorV35Section*> * sections;
// auxSection size可能为空,若不为空代表包含高光回放,在前端播放的时候,会将这些片段放在最前面,然后3倍加速播放
@property(nonatomic) NSArray<INSAnalyzeAutoEditorV35Section*> * auxSections;
@property(nonatomic) NSString* videoGroupScene;
@property(nonatomic) INSAutoEditorV35StrategyType strategyType;
@property(nonatomic) INSAutoEditorV35MemoryType memoryType;
@property(nonatomic) float maxOutputDuration;
@property(nonatomic, copy) NSArray<NSString*>* allChildVideoNames;

- (instancetype)init;

@end

NS_ASSUME_NONNULL_END
