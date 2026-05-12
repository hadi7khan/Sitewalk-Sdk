//
//  INSVideoSampleGroupTimeInfo.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/11/1.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSSampleTimeInfo : NSObject
@property (nonatomic) float srcTimeMs;
@property (nonatomic) float srcRepeatTimeMs;
@property (nonatomic) float srcProgressTimeMs;
@property (nonatomic) float srcMediaTimeMs;

@property (nonatomic) int   clipIndex;
@property (nonatomic) bool  isCutSample;

@property (nonatomic) int   segmentIndex;
@property (nonatomic) float segmentSrcTime;
@end

@interface INSVideoSampleGroupTimeInfo : NSObject

@property (nonatomic, strong, readonly) NSArray<INSSampleTimeInfo *> *timeInfos;

@end

NS_ASSUME_NONNULL_END
