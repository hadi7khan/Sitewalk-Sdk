//
//  INSSelfieStickRemove.h
//  INSCoreMedia
//
//  Created by zhou on 2023/8/8.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@class INSExporterInfo;
@class INSCorrectResult;
@interface INSSelfieStickRemoveInfo : NSObject

@property(nonatomic) INSExporterInfo *exportinfo;
@property(nonatomic) NSURL* inputVideoUrl;
@property(nonatomic)int startTimeMs;
@property(nonatomic)int endTimeMs;
@property(nonatomic)int srcFps;

@property(nonatomic) INSGyroStabFilterSetting *gyroFilterSetting;

/// TC2水平矫正开关
@property(nonatomic)BOOL correctSwitch;

/// 矫正旋转量
@property(nullable, nonatomic)INSCorrectResult *correctResult;

//model
@property(nonatomic, nonnull,copy) NSArray<INSModelIDPath*>* modelIDPathList;

+(INSSelfieStickRemoveInfo*)createDefaultInfo;

@end

@interface INSSelfieStickRemove : NSObject

-(NSError*_Nullable)setSelfieStickRemoveInfo:(INSSelfieStickRemoveInfo*) info;

-(void)stop;

-(NSError*_Nullable)process;

-(void)addProgressNotify:(void (^)(double progressValue, int errorCode)) callback;

@end



NS_ASSUME_NONNULL_END
