////
////  AutoPanoTube.h
////  INSCoreMedia
////
////  Created by tianbao wang on 2024/9/9.
////  Copyright © 2024 insta360. All rights reserved.
////
//
//#ifndef AutoPanoTube_h
//#define AutoPanoTube_h
//
//#import "AutoPano2Common.h"
//
//@class ApeiTubeResultObjC;
//@class ClipObjC;
//@class ViewObjC;
//
//
//
//@interface ApeiTubeHandleWrapper : NSObject
//
//- (instancetype)initWithString:(NSString *)str;
//- (int)getResultForVideo:(NSString *)videoName result:(ApeiTubeResultObjC **)result;
//- (void)updateRatio:(RatioEnum)ratio;
//@property (nonatomic) RatioEnum curRatio;
//
//@end
//@interface TubeFlagItem : NSObject
//@property (nonatomic, assign) int frameId;
//@property (nonatomic, assign) NSString *track_id;
//
//- (instancetype)initWithFrameId:(int)frameId track_id:(NSString*)track_id;
//@end
//// 用于包装 ApeiTubeResult
//@interface ApeiTubeResultObjC : NSObject
//@property (nonatomic, assign) int fragCount;
//@property (nonatomic, assign) BOOL hasMontage;
//@property (nonatomic, assign) int height;
//@property (nonatomic, assign) int width;
//@property (nonatomic, strong) NSString *originVideoName;
//@property (nonatomic, strong) NSArray<ClipObjC *> *clips;
//@property (nonatomic, strong) NSArray<TubeFlagItem *> *tubeFlag;
//
//- (NSArray<ClipObjC *> *)clipsContainingTime:(double)time;
//- (ClipObjC *)findById:(NSString *)track_id;
//- (ClipObjC *)findBySimpleId:(int)trackSimpleId;
//@end
//
//@interface ClipObjC : NSObject
//@property (nonatomic, strong) NSString *track_id;
//@property (nonatomic, assign) int simpleId;
//@property (nonatomic, strong) NSString *videoName;
//@property (nonatomic, assign) float fragDuration;
//@property (nonatomic, assign) float vidSrcDuration;
//@property (nonatomic, strong) NSString *clipType;
//@property (nonatomic, assign) int fps;
//@property (nonatomic, assign) int tubeScore;
//@property (nonatomic, strong) NSArray<ViewObjC *> *views;
//
//- (double)getStartMs;
//- (double)getEndMs;
//- (ViewObjC *)closestViewToTime:(double)time;
//@end
//
//@interface ViewObjC : NSObject
//
//@property (nonatomic, assign) float yaw;
//@property (nonatomic, assign) float pitch;
//@property (nonatomic, assign) float roll;
//@property (nonatomic, assign) float hfov;
//@property (nonatomic, assign) float fov;
//@property (nonatomic, assign) float distance;
//@property (nonatomic, strong) NSString *aspect;
//@property (nonatomic, strong) NSArray<NSString *> *attrs;
//@property (nonatomic, assign) int frameId;
//@property (nonatomic, assign) int originId;
//@property (nonatomic, assign) float viewScore;
//@property (nonatomic, assign) float confidence;
//
//- (double) getTime;
//@end
//
//
//#endif /* AutoPanoTube_h */
