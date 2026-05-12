//
//  INSUnifyAnimation.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/5/15.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSProjectionInfo.h"
#import "INSAnimationParams.h"
#import "INSScreenRecorder.h"
#import "INSFcpModelState.h"

NS_ASSUME_NONNULL_BEGIN

@interface FCPTimePosition : NSObject

@property (nonatomic, assign) double srcTimeMs;
@property (nonatomic, assign) double srcRepeatTimeMs;
@property (nonatomic, assign) double mediaTimeMs;
@property (nonatomic, assign) double srcProgressTimeMs;
@property (nonatomic, assign) NSInteger clipIndex;

@end

@class INSProjectionInfo;


@interface INSUnifyAnimation : NSObject
- (nullable instancetype)initWithParams:(id<FCPAnimationParams>)params;

- (BOOL)prepareAnimation NS_SWIFT_NAME(prepareAnimation());
- (FCPTimePosition*)beginPosition;
- (FCPTimePosition*)endPosition;
- (INSProjectionInfo *) getProjectionInfoByTime:(double) timestampMs aspect:(INSBvaViewAspect)aspect;

-(nonnull NSMutableArray<INSFcpModelState*> *) dumpAllModelStates:(INSBvaViewAspect)aspectEnum;
-(BOOL) serializeToJson:(NSString*)filePath;
- (INSScreenRecorder *) asScreenRecorder:(INSBvaViewAspect)aspectEnum;
- ( NSString *) DumpBrifDebugInfo;

@end

NS_ASSUME_NONNULL_END
