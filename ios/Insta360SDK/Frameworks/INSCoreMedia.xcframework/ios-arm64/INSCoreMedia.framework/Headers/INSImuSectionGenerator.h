//
//  INSImuSectionGenerator.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2023/10/16.
//  Copyright © 2023 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>

/* INSImuSectionGenerator_h */
NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger,ImuSectionErrorCode){
    ImuSectionSuccess = 0,
    ImuSectionParserError = -1001,
};

extern NSString *const kINSImuSectionErrorDomain;

@interface INSImuSection : NSObject
@property (nonatomic, assign) double startTime;
@property (nonatomic, assign) double endTime;

-(instancetype)initWithStartTime:(double)startTime endTime:(double)endTime;

@end

@class INSExtraGyroData;
@interface INSImuSectionGenerator : NSObject
@property (nonatomic, strong) NSMutableArray<INSImuSection*>* imuSections;
@property (nonatomic, strong) INSExtraGyroData* gyroData;
@property (nonatomic) float fps;

-(instancetype)initWithGyroData:(INSExtraGyroData*)gyroData;

-(NSError*)generateSections;
@end
NS_ASSUME_NONNULL_END
