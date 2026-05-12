////
////  AutoPanoTubeAnimation.h
////  INSCoreMedia
////
////  Created by tianbao wang on 2024/9/26.
////  Copyright © 2024 insta360. All rights reserved.
////
//
//#ifndef AutoPanoTubeAnimation_h
//#define AutoPanoTubeAnimation_h
//#import "AutoPanoTube.h"
//#import "INSAnimationRecorder.h"
//
//
//@interface Branch : NSObject
//
//@property (nonatomic, assign) double time;
//@property (nonatomic, assign) bool isCustomClip;//自定义视角的clip
//@property (nonatomic, strong) INSProjectionInfo *customProjectionInfo;
//@property (nonatomic, strong) ClipObjC *clip;
//@property (nonatomic, assign) bool manual;
//
//- (bool) isManual;
//- (bool) isCustom;
//- (instancetype)initWithTime:(double)time clip:(ClipObjC *)clip manual:(bool)m;
//- (instancetype)initWithProjectionInfo:(double)time _:(INSProjectionInfo *)projectionInfo;
//
//@end
//
//@interface TrimBranch : NSObject
//
//@property (nonatomic, assign) double startTime;
//@property (nonatomic, assign) double endTime;
//@property (nonatomic, strong) Branch *branch;
//
//- (instancetype)initWithStartTime:(double)startTime endTime:(double)endTime branch:(Branch *)b;
//- (NSString *)description;
//+ (NSArray<TrimBranch *> *)joinTrimBranchesIfNeeded:(NSArray<TrimBranch *> *)branches :(double)threshold;
//@end
//
//@interface TrackState : NSObject
//
////@property (nonatomic, strong) TagLog *log;
//@property (nonatomic, strong) NSMutableArray<Branch *> *selectedBranche;
//@property (nonatomic, strong) NSMutableArray<TrimBranch *> *mergedTrack;//始终排过序
//@property (nonatomic, strong) Branch *baseBranch;
//- (instancetype)initWithBaseBranch:(Branch *)baseBranch;//在mergedTrack出现空隙时，回到基础轨，一般为初始生成的0轨道
//- (TrimBranch *)getCurrentBranch:(double)time;
//- (void)selectAtTime:(double)time clip:(ClipObjC *)clip isManual:(bool)manual;
//- (void)addCustomAtTime:(double)time p:(INSProjectionInfo *)projectionInfo;
//- (NSArray<TrimBranch *> *)getMergedTrack;
//
//@end
//
//
//@interface AutoPanoTubeAnimation : NSObject<INSPlugableAnimation>
//@property(nonatomic,strong) ClipObjC* clipObj;
//- (void)updateTrackState:(ClipObjC*) clip;
//- (instancetype) initWithApeiClip:(ClipObjC*)clip;
//- (instancetype) initWithProjectionInfo:(INSProjectionInfo*)info;
//@property (nonatomic, assign) bool isCustomClip;//自定义视角的clip
//@property (nonatomic, strong) INSProjectionInfo *customProjectionInfo;
//- (void)updateRatio:(RatioEnum)ratio;
//@property (nonatomic) RatioEnum curRatio;
//@end
//
//#endif /* AutoPanoTubeAnimation_h */
