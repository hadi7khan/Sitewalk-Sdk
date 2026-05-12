//
//  INSAnalyzeConfigHybridEdit.h
//  INSCoreMedia
//
//  Created by shangyizhou on 2025/5/7.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSVideoAsset.h"
#import "INSAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSSceneModelMap.h"
#import "INSAnalyzeConfigBase.h"
#import "INSProposalsBuffer.h"
#import "INSAnalyzeDataSourceBase.h"
#import "INSAnalyzerResultHybridEdit.h"

NS_ASSUME_NONNULL_BEGIN

// 拍摄模式枚举 (SHOOTING_MODE)
typedef NS_ENUM(NSInteger, INSHybridEditShootingMode) {
    INSHybridEditShootingModeVideoNormal = 0,             // 普通录像（包括全景和平面）
    INSHybridEditShootingModeVideoBulletTime = 1,         // 子弹时间（全景）
    INSHybridEditShootingModeVideoTimelapse = 2,          // 延时摄影（包括全景和平面）
    INSHybridEditShootingModePhotoNormal = 3,             // 普通拍照（包括全景和平面）
    INSHybridEditShootingModePhotoHDR = 4,                // HDR拍照（包括全景和平面）
    INSHybridEditShootingModePhotoIntervalShooting = 5,   // 间隔拍照（包括全景和平面）
    INSHybridEditShootingModeVideoHDR = 6,                // HDR录像（包括全景和平面）
    INSHybridEditShootingModePhotoBurst = 7,              // 连拍（包括全景和平面）
    INSHybridEditShootingModeVideoStaticTimelapse = 8,    // 定位延时
    INSHybridEditShootingModeVideoTimeshift = 9,          // 移动延时（包括全景和平面）
    INSHybridEditShootingModePhotoAebNightMode = 10,      // 夜景录像
    INSHybridEditShootingModeVideoSuperNormal = 11,       // 自由比例录像（包括全景和平面）
    INSHybridEditShootingModeVideoLoopRecording = 12,     // 循环录影（包括全景和平面）
    INSHybridEditShootingModePhotoStarlapse = 13,         // 星空模式（全景）
    INSHybridEditShootingModePhotoPanoMode = 14,
    INSHybridEditShootingModeVideoFpv = 15,
    INSHybridEditShootingModeVideoMovie = 16,
    INSHybridEditShootingModeVideoSlowMotion = 17,        // 慢动作（平面）
    INSHybridEditShootingModeVideoSelfie = 18,
    INSHybridEditShootingModePureShotPlus = 19,
    INSHybridEditShootingModeVideoPure = 20,
    INSHybridEditShootingModeVideoStarlapse = 21,         // 星空延时（平面）
    INSHybridEditShootingModePhotoStartrail = 22,
    INSHybridEditShootingModeVideoDashCam = 23,           // 行车记录仪模式（包括全景和平面）
    INSHybridEditShootingModeVideoVirPtz = 24,            // 动态跟拍 (全景)
    INSHybridEditShootingModeVideoIev = 27,
    
    //算法增加的，不是直接从MediaType转换，新开一个区位
    INSHybridEditShootingModeFolderTypeIntervalVideo = 100, // 间隔录像（平面）
    INSHybridEditShootingModePhotoLive = 101               // livephoto
};

/**
 *  输入素材类型
 *  通过文件尾判断是视频还是图片，比如 src_type = 全景，shooting_mode = normal 走 apei
 */
typedef NS_ENUM(NSInteger, INSHybridEditSrcType) {
    INSHybridEditSrcTypePlane = 0, // 平面
    INSHybridEditSrcTypePanorama = 1, // 全景
    INSHybridEditSrcTypeSingleFisheye = 2 // 单鱼眼
};

//IOS config及调用方法
@interface INSHybridEditFrontConfigSingle : NSObject

@property (nonatomic, nonnull, copy) NSString *videoName; // 素材名称

@property (nonatomic, nonnull, strong) NSArray<NSString *> *urls; // url，只给抽帧用的

@property (nonatomic, nonnull, copy) NSString *rootDir; // 素材缓存根目录

@property (nonatomic, copy, nullable) NSString *stabilizerPath; // 防抖缓存路径，app自己处理非法的防抖缓存，确保缓存可用

//@property (nonatomic, assign) double start; // 用作trim素材，经产品确认单个素材只trim一段
//
//@property (nonatomic, assign) double end; // 用作trim素材，经产品确认单个素材只trim一段

@property (nonatomic, nonnull, strong) NSArray<NSNumber*> *trimStartInMsArray;

@property (nonatomic, nonnull, strong) NSArray<NSNumber*> *trimEndInMsArray;

@property (nonatomic, assign) int index; // 用户选择顺序，防止反序列化参数时乱序

@property (nonatomic, assign) double speedFactor; // 计算分析时候的fps用来处理慢动作，子弹时间等场景使用,普通视频传1.0

@property (nonatomic) BOOL isStitched; // 是否是拼接好的 (比如云素材传入的1M副码流)

@property (nonatomic, assign) BOOL hasCameraFrontResult; // 是否有相机机内结构化结果，批量处理VideoInfo时候需要获取

@property (nonatomic, assign) INSHybridEditShootingMode shootingMode; // 拍摄模式

@property (nonatomic, assign) INSHybridEditSrcType srcType; // 素材类型

@property (nonatomic, assign) double fps; // 需要传入素材的fps，把图片当做视频一般fps是30

@property (nonatomic, assign) double videoMediaDuration; // 变速后的总时长，现在用于移动延时

@property (nonatomic, assign) bool shouldBvaTrimForApei;


@end

/// 混剪前端回调需要的渲染信息
@interface INSHybridEditFrontDataSource : INSAnalyzeDataSourceBase
@property (nonatomic, assign) float yfovRad; /// yfov 弧度
@property (nonatomic, assign) float distance; /// distance [0-1]
@property (nonatomic, assign) float yawRad;   /// yaw 弧度
@property (nonatomic, assign) float pitchRad; /// pitch 弧度
@property (nonatomic, assign) float rollRad;  /// roll 弧度
@property (nonatomic, copy) NSString *animationJsonName; /// 针对全景运镜透传json的名字
@end


// 暴露给 App 使用的 Config
@interface INSHybridEditFrontConfig : NSObject

@property (nonatomic, strong) NSArray<INSHybridEditFrontConfigSingle *> * configList;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* editorModelIDPathList; // 混剪需要模型

@property (nonatomic, nonnull, copy) NSString *hybridEditRootDir; // 混剪缓存根目录

@property (nonatomic, assign) BOOL isAddVideo; // 这次跑算法是不是由于新增视频

@property (nonatomic, copy) NSString *hybridEditMusicJson; // 更新音乐时设置音乐输入json

@property (nonatomic, copy) NSString *videoGroupScene; // 新增素材时设置场景识别结果
@property (nonatomic, assign) float currMaxOutputDuration;  //新增素材时， 需要传入上次的最大成片时长
@property (nonatomic, strong) NSArray<INSAnalyzeHybridEditSection*> *sections; // 更新音乐或新增素材时设置输入section
@property (nonatomic, strong) INSAnalyzeHybridEditOutputMusic *musicResult; //新增素材时，需要传入上次的音乐结果
@property (nonatomic, assign) double musicTotalTime;  //新增素材时，需要传入上次的音乐总时长
@property (nonatomic, assign) BOOL isMusicJson;  //新增素材时， 需要传入上次是否用的是音乐json

@property (nonatomic, assign) float minOutputDuration; // 本次成片的最小时长
@property (nonatomic, assign) float maxOutputDuration; // 本次成片的最大时长
@property (nonatomic, assign) BOOL returnMaxDuration;
@property (nonatomic, assign) BOOL allowDuplicateSection;
@property (nonatomic, assign) BOOL applyTimeFix;

@end

NS_ASSUME_NONNULL_END
