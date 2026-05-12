//
//  INSMultiTargetPlusHero.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/9/22.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSGyroPBPlayer;
@class INSMultiTrackerConfiguration;
@class INSHeroFollowTrackerConfiguration;

typedef NS_ENUM(NSInteger, INSMultiTargetPlusHeroErrorCode) {
    INSMultiTargetPlusHeroErrorCodeUnknown = 0,
    INSMultiTargetPlusHeroErrorCodeAlgo = -10001,
    INSMultiTargetPlusHeroErrorCodeJsonWriteFail = -10002,
};


@interface INSMultiTargetPlusHeroConfiguration : NSObject

@property (nonatomic) INSMultiTrackerConfiguration *multiTargetConfig;

@property (nonatomic) INSHeroFollowTrackerConfiguration *heroFollowConfig;

@property (nullable, nonatomic, copy) NSString *offset;

@property (nullable, nonatomic) INSGyroPBPlayer *gyroPlayer;

@property (nonatomic) BOOL logOn;

@property (nonatomic) double fps;

@property (nonatomic) BOOL visualDebug;

@property (nonatomic, copy) NSString *visualDebugDir;

//model
@property(nonatomic, nonnull,copy) NSArray<INSModelIDPath*>* modelIDPathList;

@end

@interface INSMultiTargetPlusHero : NSObject

@property (nonatomic, readonly) INSMultiTargetPlusHeroConfiguration *config;

- (nullable instancetype)initWithConfiguration:(INSMultiTargetPlusHeroConfiguration *)config;

/**
analyze一帧，内部调用一次CVPixelBufferRetain，调用者需要记得手动释放输入的pixelBuffer

@param pixelBuffer fisheye image, the first image in 5.7k file. Or double fisheye image in 4K or lrv file.
@param rightPixelBuffer fisheye image, the second image in 5.7K file. Will be nil in 4K or lrv file.
@param timestampMs timestamp in MS
@return 是否成功。无论是否成功，都可以继续执行
*/
- (BOOL) analyzePixelBuffer:(CVPixelBufferRef)pixelBuffer rightPixelBuffer:(CVPixelBufferRef _Nullable)rightPixelBuffer timestampMs:(double)timestampMs;

/// 所有帧执行完analyzePixelBuffer后，调用一次该方法
- (NSError*_Nullable)finishAnalyze;

/**
refine一帧，内部调用一次CVPixelBufferRetain，调用者需要记得手动释放输入的pixelBuffer

 @param pixelBuffer fisheye image, the first image in 5.7k file. Or double fisheye image in 4K or lrv file.
 @param rightPixelBuffer fisheye image, the second image in 5.7K file. Will be nil in 4K or lrv file.
 @param timestampMs timestamp in MS
 @return 是否成功。无论是否成功，都可以继续执行
*/
- (BOOL) refinePixelBuffer:(CVPixelBufferRef)pixelBuffer rightPixelBuffer:(CVPixelBufferRef _Nullable)rightPixelBuffer timestampMs:(double)timestampMs;

/// 所有帧执行完refinePixelBuffer后，调用一次该方法
- (NSError *_Nullable)finishRefine;

/// 结束分析，会生成json文件；
- (NSError *_Nullable)finish;

/// 做中途取消或者即将销毁对象前（如退出页面）调用，来保证线程安全释放内部对象
- (void)shutdown;

@end

NS_ASSUME_NONNULL_END
