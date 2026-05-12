//
//  INSAutoClipV3Backend.m
//  INSCoreMedia
//
//  Created by dml on 2023/7/31.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSAutoEditorV3.h"
#import "INSSceneModelMap.h"
#pragma mark - INSAutoEditorV3BackendInputConfig

typedef NS_ENUM(NSInteger, INSAutoEditorV3StrategyType) {
    INSAutoEditorV3StrategyTypeNone = 0,
    INSAutoEditorV3StrategyTypeHighlight = 1,
    INSAutoEditorV3StrategyTypeFlashbackStory = 2,
    INSAutoEditorV3StrategyTypeStory = 3,
    INSAutoEditorV3StrategyTypeBurnCut = 4,
};

#pragma mark - INSAutoEditorV3BackendInputConfig
typedef NS_ENUM(NSInteger, INSAutoEditorV3EffectType) {
    INSAutoEditorV3EffectTypeNone = 0,
    INSAutoEditorV3EffectTypeHighlight = 1,
};

#pragma mark - INSAutoEditorV3MusicInfo
@interface INSAutoEditorV3MusicInfo : NSObject

@property(nonatomic) float startTime;
@property(nonatomic) float endTime;

@end

#pragma mark - INSAutoEditorV3BackendInput
@interface INSAutoEditorV3EffectInfo : NSObject

@property(nonatomic) INSAutoEditorV3EffectType effectType;
@property(nonatomic) float time;

@end


#pragma mark - INSAutoEditorV3BackendInput
@interface INSAutoEditorV3BackendInput : NSObject

@property(nonatomic) INSAutoEditorV3StrategyType strategyType;

@property(nonatomic, copy) NSString * musicPath;
@property(nonatomic, copy) NSString * musicType;

@property(nonatomic) INSAutoEditorV3MusicInfo *musicInfo;

@property(nonatomic) NSArray<INSAutoEditorV3MiddleResult*>* middleResults;

@property(nonatomic) float requiredTimeS;

@property(nonatomic) BOOL isTC2Mode; // 是否是间隔录像

@end


#pragma mark - INSAutoEditorV3Result
@interface INSAutoEditorV3Result : NSObject

@property(nonatomic) INSAutoEditorV3StrategyType strategyType;
@property(nonatomic) NSArray<INSAutoEditorV3Section*>* mainSection;
@property(nonatomic) NSArray<INSAutoEditorV3Section*>* auxSection;
@property(nonatomic) NSArray<INSAutoEditorV3EffectInfo*>* effectInfo;
@property(nonatomic) INSAutoEditorV3MusicInfo *musicInfo;

@end



#pragma mark - INSAutoEditorV3GeneralBackend
#pragma mark - INSAutoEditorV3GeneralBackend
@interface INSAutoEditorV3GeneralBackend : NSObject
-(NSError*)load:(NSArray<INSModelIDPath*>*)PackagedModelInfo;

-(INSAutoEditorV3Result*)getSectionFromMiddleResults:(INSAutoEditorV3BackendInput*)backendInput error:(NSError**)error;

-(void)cancel;

+(NSError*)validateInputData:(INSAutoEditorV3MiddleResult*)middleResult;

@end

