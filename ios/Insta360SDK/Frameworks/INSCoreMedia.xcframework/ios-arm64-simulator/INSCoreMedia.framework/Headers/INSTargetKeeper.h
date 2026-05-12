//
//  INSTargetKeeper.h
//  INSCoreMedia
//
//  Created by zhou on 2024/1/18.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSTargetKeeper_h
#define INSTargetKeeper_h

#import <GLKit/GLKit.h>
#import <Foundation/Foundation.h>
#import "INSProposalsBuffer.h"
#import "INSProjectionInfo.h"
#import "INSScreenRecorder.h"
#import "INSDisplay.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAutoPanoCutDataSource : NSObject

@property(nullable, nonatomic) INSProposalsBuffer * forwardBuffer;
@property(nullable, nonatomic) INSProposalsBuffer * panoEditorBuffer;

@end

@interface INSAutoPanoCutSection : NSObject

@property(nonatomic) int sectionID;
@property(nonatomic) double startTimeMs;
@property(nonatomic) double endTimeMs;
@property(nullable, nonatomic) NSArray<NSNumber*>* targetIDs;

@end

// 在屏幕上的追踪框，四边形，不一定是矩形 lt, rt, rb, lb
@interface INSAutoPanoCutTargetBox : NSObject

@property(nonatomic) GLKVector2 lt;
@property(nonatomic) GLKVector2 rt;
@property(nonatomic) GLKVector2 rb;
@property(nonatomic) GLKVector2 lb;

// 判断返回的box是否朝向camera
-(bool)isFacingCamera;
// 判断屏幕上*归一化*的一点是否在四边形内，正中心输入(0.5, 0.5)
-(bool)isPointinside:(GLKVector2)point;

@end

//@class Target;

@interface INSAutoPanoCutTarget : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>

@property(nonatomic) int targetID;
@property(nonatomic) double startTimeMs;
@property(nonatomic) double endTimeMs;
@property(nonatomic, copy) NSString *clsName;

// only the orientation is valid.
- (INSProjectionInfo *) getProjectionInfoByTime:(double) timestampMs;
- (nullable INSAutoPanoCutTargetBox *) getTargetBoxOnScreen:(double) timestampMs rotation:(GLKQuaternion) rotation distance:(double)distance xfov:(double)cameraXFov aspect:(double)cameraAspect;
- (INSScreenRecorder *) getScreenRecorder : (INSDisplay *)display;

//getScreenRecorder2 比 getScreenRecorder 获取了更精准的fov,distance,preRoll
- (INSScreenRecorder *) getScreenRecorder2 : (INSDisplay *)display;

/// @brief getScreenRecorder3 获取的是新页面的9x16下的数据 ，内部的比例映射会在INSScreenRecorder中进行
/// @param display ⚠️ 这里的display需要app传一个9x16 去畸变关的display下来
- (INSScreenRecorder *) getScreenRecorder3 : (INSDisplay *)display;

-(void) updateAutoPanoCutTarget:(INSScreenRecorder*) record;
-(int) getFps;

@end

@interface INSAutoPanoCutTargetWithScore : NSObject

@property(nonatomic) double score;
@property(nonatomic) INSAutoPanoCutTarget* target;

@end

@interface INSAutoPanoCutTargetKeeper : NSObject


///@brief initWithDatasource
///@param use9x16Apsect 是否获取9:16的比例 这里的逻辑是：新的页面传入true, 旧的页面传入false
///@param fps
///@param datasource 数据源
- (instancetype) initWithDatasource:(INSAutoPanoCutDataSource *)datasource fps:(double) fps use9x16Apsect:(bool)use9x16Apsect;

- (nullable NSArray<INSAutoPanoCutSection*> *)getSections;
- (nullable NSArray<NSNumber*>*)getTargetIDsByTime:(double) timestampMs;
- (nullable NSArray<INSAutoPanoCutTargetWithScore*>*)getTargetsByTime:(double) timestampMs;
- (nullable INSAutoPanoCutTarget *)getTargetByID:(int) targetID;

@end


NS_ASSUME_NONNULL_END

#endif /* INSAutoPanoCutTargetKeeper_h */
