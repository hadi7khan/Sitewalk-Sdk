//
//  BigboomTracksWrapper.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2024/12/12.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef BigboomTracksWrapper_h
#define BigboomTracksWrapper_h
#import <Foundation/Foundation.h>
#import "INSScreenRecorderModel.h"
@class INSScreenRecorder;
@class INSApeiRecorder;

@interface INSBigboomView : NSObject

@property (nonatomic, assign) double timestampMs;
@property (nonatomic, strong) NSArray<NSNumber *> *sfov;
@property (nonatomic, assign) NSInteger trackID;
@property (nonatomic, assign) NSInteger originID;
@property (nonatomic, assign) NSInteger frameID;

- (double) getYawAngle;
- (double) getPitchAngle;
- (double) getRollAngle;
- (double) getHFovAngle;// 0-180
- (double) getFovAngle;// 0-180
- (double) getDistance; // 0-1

- (INSScreenRecorderModel *)toModelWithAspect:(double)aspect fps:(double)fps;

- (INSScreenRecorderModel *)toModelWithFovProjectionMap:(double)aspect fps:(double)fps optim:(bool)isOptim refactor:(bool)isRefactor deDistortion:(bool)deDistortion;

@end

@interface INSBigboomTrack : NSObject
@property (nonatomic,assign)int track_id;
@property (nonatomic,strong) INSApeiRecorder *recorder;
@end
#endif /* BigboomTracksWrapper_h */
