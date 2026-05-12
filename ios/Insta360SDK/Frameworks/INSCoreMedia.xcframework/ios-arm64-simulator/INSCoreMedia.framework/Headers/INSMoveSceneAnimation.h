//
//  INSMoveSceneAnimation.h
//  INSCoreMedia
//
//  Created by dml on 2022/1/28.
//  Copyright © 2022 insta360. All rights reserved.
//

#import "INSMoveSceneGenerator.h"

NS_ASSUME_NONNULL_BEGIN

@class INSScreenRecorderModel;
@class INSAnimationRecorder;
@class INSTimeScale;
//@protocol INSPlugableAnimation <NSObject>;
#pragma mark - INSMoveSceneStatus

typedef NS_ENUM(NSInteger, INSMoveSceneStatus){
    INSMoveSceneStatusSuccess = 0,
    INSMoveSceneStatusGyrodatesError = 156,
    INSMoveSceneStatusCircleError = 157,
    INSMoveSceneStatusPitchError = 158,
    INSMoveSceneStatusTimeShortError = 159,
    INSMoveSceneStatusOtherError = 160,
};


#pragma mark - INSMoveSceneClip

@interface INSMoveSceneClip : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) double startTimeMs;
@property (nonatomic) double endTimeMs;
@property (nonatomic, strong) NSArray<INSTimeScale*> *timescales;

@end

#pragma mark - INSMoveSceneAnimationResult

@interface INSMoveSceneAnimationResult : NSObject <NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) INSMoveSceneStatus status;

@property (nonatomic) double totalStartTimeMs;
@property (nonatomic) double totalEndTimeMs;

@property (nonatomic) double xfov;
@property (nonatomic) double distance;
 
@property (nonatomic, strong) NSArray<INSMoveSceneClip*> *clips;
@property (nonatomic, strong) NSArray<NSArray<INSScreenRecorderModel*>*> * _Nullable recorderModelArray2;

@end

#pragma mark - INSMoveSceneAnimation

@interface INSMoveSceneAnimation: NSObject <NSSecureCoding, NSCopying, NSMutableCopying>

@property (nonatomic) double clipTimeMs;


- (instancetype)initWithResult:(INSMoveSceneAnimationResult*)result;

- (NSArray<INSMoveSceneClip*>*)getClips;

- (nullable INSAnimationRecorder *)getRecorder;

- (void)setFov:(double)fov;


@end

NS_ASSUME_NONNULL_END
