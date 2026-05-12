//
//  INSFcpModelState.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/5/22.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSFcpModelState_h
#define INSFcpModelState_h
#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSFcpModelState : NSObject


@property (nonatomic) double timestamp;
@property (nonatomic) float yFovRadius;//3.14
@property (nonatomic) float yawRadius;//3.14
@property (nonatomic) float pitchRadius;//3.14
@property (nonatomic) float distanceNormalized;//0-1
@property (nonatomic) float rollRadius;//注意，这里转角度
@property (nonatomic) float aspect;
@property (nonatomic) int modelAlpha;
@property (nonatomic) GLKQuaternion orientation;


@property (nonatomic, copy) NSString *extraInfo;


@end

NS_ASSUME_NONNULL_END
#endif /* INSFcpModelState_h */
