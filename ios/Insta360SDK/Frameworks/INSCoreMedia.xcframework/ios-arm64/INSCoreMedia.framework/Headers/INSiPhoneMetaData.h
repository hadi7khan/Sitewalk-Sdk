//
//  INSiPhoneMetaData.h
//  INSCoreMedia
//
//  Created by HFY on 2020/11/27.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>


typedef NS_ENUM(NSInteger, INSiPhoneSweepMode){
    INSiPhoneSweepModeHorizonal,
    INSiPhoneSweepModeVertical
};

typedef NS_ENUM(NSUInteger, INSPhoneSubMediaType) {
    INSPhoneSubMediaTypeVideoNormal = 0,
    INSPhoneSubMediaTypeVideoBulletTime = 1,
    INSPhoneSubMediaTypeVideoTimelapse = 2,
    INSPhoneSubMediaTypePhotoNormal = 3,
    INSPhoneSubMediaTypePhotoHdr = 4,
    INSPhoneSubMediaTypePhotoIntervalShooting = 5,
    INSPhoneSubMediaTypeVideoHdr = 6,
    INSPhoneSubMediaTypePhotoBurst = 7,
    INSPhoneSubMediaTypeVideoStaticTimelapse = 8,
    INSPhoneSubMediaTypeVideoTimeshift = 9,
    INSPhoneSubMediaTypePhotoAebNightMode = 10,
    INSPhoneSubMediaTypeVideoSuperNormal = 11,
    INSPhoneSubMediaTypeVideoLooprecording = 12,
    INSPhoneSubMediaTypePhotoStarlapse = 13,
    INSPhoneSubMediaTypePhotoPanoMode = 14,
    INSPhoneSubMediaTypeVideoFpv = 15,
    INSPhoneSubMediaTypeVideoMovie = 16,
    INSPhoneSubMediaTypeVideoSlowMotion = 17,
    INSPhoneSubMediaTypeVideoSelfie = 18,// 是一种特殊的视频格式，并不意味着是反插视频
    INSPhoneSubMediaTypePhotoPureShotPlus = 19,// PureShotPlus 图片
    INSPhoneSubMediaTypeVideoPure = 20,
    INSPhoneSubMediaTypeVideoStarlapse = 21,
    INSPhoneSubMediaTypePhotoStartrail = 22,
    INSPhoneSubMediaTypeVideoBasketball = 23,// 篮球模式视频
};


typedef NS_ENUM(NSUInteger, INSBasketballType) {
    INSBasketUndefined = 0,
    INSFullOriginal = 1,
    INSHalfOriginal = 2,
    INSFullHighlight = 3,
    INSHalfHighlight = 4,
};

typedef NS_ENUM(NSUInteger, INSBasketballTeam) {
    INSTeamUndefined = 0,
    INSHomeTeam = 1,
    INSGuestTeam = 2,
};

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneMetaData : NSObject

//@property(nonatomic)int version;
//@property(nonatomic)BOOL isInit;
//@property(nonatomic,copy)NSString *cameraName;
//@property(nonatomic)double firstTimestampMs;
//@property(nonatomic)double delayTimeMs;
//@property(nonatomic)double sweepTimeMs;
//@property(nonatomic)INSiPhoneSweepMode sweepMode;
@property(nonatomic)double first_frame_time; // 存储第一帧视频图像对应的时间戳，单位 ms
@property(nonatomic)double alignment_time; // 开始录制时和第一帧图像时间戳之间的偏移时间，可能为0，单位 ms
@property(nonatomic)double xfov; // 按下录制瞬间、视频播放时横向的fov
@property(nonatomic)double yfov; // 按下录制瞬间、视频播放时纵向的fov
@property(nonatomic)double gyro_quency; // 陀螺仪采样频率，单位 Hz
@property(nonatomic)bool is_need_scene_recognition; // 是否需要场景识别，默认为false
@property(nonatomic)INSPhoneSubMediaType subMediaType;
@property(nonatomic)INSBasketballType basketballType;
@property(nonatomic)INSBasketballTeam basketballTeam;
@property(nonatomic)NSMutableArray* goal_times;

@end

NS_ASSUME_NONNULL_END
