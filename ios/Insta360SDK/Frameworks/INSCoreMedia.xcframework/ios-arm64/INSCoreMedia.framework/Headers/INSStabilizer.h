//
//  INSStibilizer.h
//  INSCoreMedia
//
//  Created by HFY on 2021/11/3.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN
@class INSOffsetConvertOption;


extern NSString *const kINSStabilizerErrorDomain;
typedef NS_ENUM(NSInteger, INSStabilizerErrorCode) {
    INSStabilizerErrorCodeSuccess = 0,
    
    /// init error
    INSStabilizerErrorCodeAsssetNil = -1001,
    INSStabilizerErrorCodeOptionNil = -1002,
    INSStabilizerErrorCodeCreateFail = -1003,
    
    /// load data error code
    INSStabilizerErrorCodeLoadDataAlreadyLoad = -2001,
    INSStabilizerErrorCodeLoadDataOutOfMemory = -2002,
    INSStabilizerErrorCodeLoadDataInternalError = -2003,
    INSStabilizerErrorCodeLoadDataCacheFileError = -2004,
    INSStabilizerErrorCodeLoadDataBullettimeCacheError = -2005,
    INSStabilizerErrorCodeLoadDataSecCacheFileError = -2006,
    INSStabilizerErrorCodeLoadDataCancelLoad = -2007,
    INSStabilizerErrorCodeLoadDataInvalidGyroTimestamp = -2008,
    INSStabilizerErrorCodeLoadDataNoExtraInfo = -2009,
    
    /// update dynamic param error
    INSStabilizerErrorCodeStabilizerNil = -3001,
    INSStabilizerErrorCodeDynamicParamNil = -3002,
    INSStabilizerErrorCodeParamInvalid = -3003,
};

typedef NS_ENUM(NSInteger, INSStabilizerStabMode) {
    /// 关闭防抖
    INSStabilizerStabModeOff = -1,
    /// 全防
    INSStabilizerStabModeStill = 0,
    /// 移除yaw方向的防抖, 用于directional lock, view can only move arround z-axis (pan move)
    INSStabilizerStabModeZDirectional = 1,
    /// 开防抖、开水平矫正，即full-direcional
    INSStabilizerStabModeFullDirectional = 2,
    ///不校准地平线, 即free-footage, total free camera mode, camera can move through three axis
    INSStabilizerStabModeFreeFootage = 4,
    ///  //处理翻转
    INSStabilizerStabModeFlipEffect = 22,
    ///开防抖、平均姿态矫正，即relative-refine
    INSStabilizerStabModeRelativeRefine = 8,
    ///开防抖、开水平矫正，即absulute-refine
    INSStabilizerStabModeAbsoluteRefine = 9,
    ///子弹时间
    INSStabilizerStabModeBulletTime = 5,
    /// Pano Fpv
    INSStabilizerStabModePanoFPV = 23,
    /// IMMERSION 模式
    INSStabilizerStabModeImmersion = 24
};

typedef NS_ENUM(NSInteger, INSStabilizerFilterType) {
    INSStabilizerFilterTypeUnknown = -1,
    INSStabilizerFilterTypeBrute,
    INSStabilizerFilterTypeAkf
};


typedef NS_ENUM(NSInteger, INSStabilizerFootageFilterType) {
    INSStabilizerFootageFilterTypeUnknown = -1,
    /// FootageOrientFilter_KF will be used, new method smooth orient
    INSStabilizerFootageFilterTypeOrient = 1,
    /// only for offline filter, support auto fov
    INSStabilizerFootageFilterTypeAutoFov = 4,
};

/// @deprecated For online stabilizer,  not support yet.
typedef NS_ENUM(NSInteger, INSStabilizerOnlineFilterType) {
    INSStabilizerOnlineFilterTypeUnknown = -1,
    INSStabilizerOnlineFilterTypeGimble = 0,
    INSStabilizerOnlineFilterTypeNonlinearSlidingWin = 1,
    INSStabilizerOnlineFilterTypeNonlinear = 2,                 // no buffer needed, for pano
    INSStabilizerOnlineFilterTypeNonlinearSlidingWinPro = 3,
    INSStabilizerOnlineFilterTypePathPlanSlidingWin = 4,
    INSStabilizerOnlineFilterTypeNonLinearNoBuffer = 5,
};

/* @brief set current projection type to filter, to avoid out of bounds
* @param projectType: 0 means stereo scopic, 2 means panini, relate to current camera projection type
 * @note  can set after LoadData(),but decrease performance,recalculate the filter data
*/

/// 适用于广角视频，想使用panini的场景, 需要传入INSStabilizerProjectTypePanini，防止画面出界
/// 默认值为INSStabilizerProjectTypeStereoScopic，全景视频可以传入这个值，或者不传.
typedef NS_ENUM(NSInteger, INSStabilizerProjectType) {
    INSStabilizerProjectTypeStereoScopic = 0,
    INSStabilizerProjectTypePanini = 2
};

@class INSIdxTimed;
@interface INSStabilizerDynamicParam : NSObject <NSCopying, NSMutableCopying>

@property (nonatomic) INSStabilizerStabMode stabMode;

/// 当需要支持autofov时， 使用INSStabilizerFootageFilterTypeAutoFov， 其他非still全防模式，使用INSStabilizerFootageFilterTypeOrient
@property (nonatomic) INSStabilizerFootageFilterType footageFilterType;

@property (nonatomic) INSStabilizerOnlineFilterType onlineFilterType;
/// in [0, 800]
@property (nonatomic) double distance;

/// in degree
@property (nonatomic) double yFov;

@property (nonatomic) double heightWidthRatio;

@property (nonatomic) double autoFovRange;

@property (nonatomic, nullable, copy) NSString *offset;

//@property (nonatomic) INSStabilizerOnlineFilterType onlineFilterType;

/// 全景素材不能设置fov，需要设置为YES，其他默认为NO
@property (nonatomic) BOOL enableIngoreFov;

/// 暗光防抖，默认为NO
@property (nonatomic) BOOL enableNightMode;

/// freeFootage模式下会生效的一个参数，默认为NO
@property (nonatomic) BOOL enableGravityCalib;

/// 拷贝时为浅拷贝
@property (nonatomic, nullable, copy) NSArray<NSNumber *> *videoAccuratePtsList DEPRECATED_MSG_ATTRIBUTE("Please use videoAccurateIdxTimeList");;

/// @brief 精准时间戳，拷贝为浅拷贝。使用INSIdxTimed是为了处理循环录影文件
@property (nonatomic, nullable, copy) NSArray<INSIdxTimed *> *videoAccurateIdxTimeList;

@property (nonatomic) INSStabilizerProjectType projectionType;
@end


@interface INSStabilizerParam : NSObject

/// whether to detect the stabType by file metadata, if false, use "preferredStabType" to setup what type was used. default is YES
@property (nonatomic) BOOL detectStabMode;

// if detectStabType is false, this "preferredStabType" will be used. default value is "INSStabilizerStabModeSkill"
@property (nonatomic) INSStabilizerStabMode preferredStabMode;

// whether to detect the filterType by file metadata, if false, use "preferredFilterType" to setup what type was used. default is YES
@property (nonatomic) BOOL detectStabilizerFilterType;

/*
 * if detectStabilizerType is false, this "preferredFilterType" will be used. default value is "BRUTE". But if detectStabilizerType is true, the stabilizer's stabilizerFilteType is "AKF"

 * NOTE: this only determined which enum value was used.
 */
@property (nonatomic) INSStabilizerFilterType preferredStabilizerFilterType;

/// for large file or timelapse video, this should be set to true for lower memory usage，默认为false
@property (nonatomic) BOOL readInStreamMode;

// if readInStreamMode is true, the stabilizer will load readBatchCount gyros each time. default is 8 * 1024. And Android is 50 * 1024
@property (nonatomic) NSUInteger streamBatchCount;

/// specify an subrange of the gyro data
@property (nonatomic) NSRange timestampRange;

// Buffer that the binary data of Stabilizer stored in. if this buffer was not empty, it means we load gyro data from here rather than from file.
//直接用缓存buffer加载（不推荐，会比较占用内存）。当serializedStabilizerUrlPath与stabilizerCacheData都被配置的时候，底层会优先使用stabilizerCacheData.
@property (nonatomic, nullable) NSData *stabilizerCacheData;

@property (nonatomic, nullable) NSData *bulletTimeCacheData;

// Buffer that the binary data of Secondary Stabilizer stored in, 无人机镜头”瞳“有这个属性
@property (nonatomic, nullable) NSData *stabilizerSecCacheData;

// Url that binary serialized gyro-data stored,if this url isn't empty,it means we can load gyro data from this file
// Why need this: althouht it's slow than buffer,it can reduce peak memory usage,this means a lot for Android/iOS
@property (nonatomic, nullable, copy) NSString *serializedStabilizerUrlPath;

// similar with serializedStabilizerUrl,but it's for secondary stabilizer buffer
@property (nonatomic, nullable, copy) NSString *serializedStabilizerSecUrlPath;

/// ！！防抖算法不支持这个配置，所以不支持
///@property (nonatomic, nullable) NSString *serializedBulletTimeCacheUrlPath;

/// default is NO
@property (nonatomic) BOOL singleGyroStabilizer;

/// 是否开启暗光防抖, default is NO
@property (nonatomic) BOOL opticalModeOn;

/// 开启暗光防抖才会生效，如果素材是 hdr 需要设置为20f, 其他情况一律设置为0，默认为0
@property (nonatomic) CGFloat opticalModeFeedTimeOffsetMs;

///
@property (nonatomic, nullable) INSOffsetConvertOption *offsetConvertOption;

/// NOTE: -1.0 means not froze. default is -1
@property (nonatomic) double momentFroze;

// if true, load all imu's gyro data from file if have, otherwise, only load first imu's gyro data. default YES
@property (nonatomic) BOOL preferMultiIMU;

+ (instancetype)defaultStabilizerParam;

@end

@protocol INSStabilizerI <NSObject>

@end

@interface INSStabilizer : NSObject <INSStabilizerI>

/// 是否开启内部directional（渲染时），默认值为true
@property (nonatomic, readonly) BOOL enableInnerDirectional;

-(BOOL) GetCustomData;

-(BOOL) HasCustomData;

@end

@interface INSStabilizer (GyroFeature)
/// 更新完参数之后进行调用，会实时生效
- (void)setEnableInnerDirectional:(bool)enable;

@end

@interface INSRealtimeStabilizerParam : NSObject

@property (nonatomic, copy) NSString *offset;

/// 是否是 ONE R 反插广角类型，默认为false
@property (nonatomic) BOOL isSelfie;

@property (nonatomic) INSStabilizerStabMode preferredStabMode;

///default value is "BRUTE". NOTE: this only determined which enum value was used.
@property (nonatomic) INSStabilizerFilterType preferredStabilizerFilterType;

@property (nonatomic) double maxFilterAngleDegree;

/// sourceType是否为INSGyroDataSourceTypeLiteGyro，决定了防抖数据的是否要反转xy, 默认为false
@property (nonatomic) bool isLiteGyro;

/// 防抖缓存帧数，默认为5
@property (nonatomic) int windSize;

/// previewer fps, default 29.97
@property (nonatomic) double fps;

/// 消除rolling-shutter效应的参数，与render的sweepTime属性设置相同，默认为0，必须按照精确值设置，单位:s
@property (nonatomic) double sweepTime;

@end

NS_ASSUME_NONNULL_END
