//
//  INSFiltersInfo.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/5/16.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSBELicenseHelper.h"
#import "INSExtraAAAData.h"
#import "INSiPhoneTrackInfoData.h"
#import "INSSceneModelMap.h"
#import "INSBeispStaticData.h"
#import "INSBeispDynamicData.h"
NS_ASSUME_NONNULL_BEGIN
@class INSVideoAsset;
@class INSImageAsset;
@class INSCloudAsset;
@class INSUnderWaterPrecompution2;
@class INSRecentStyleResult;
@class INSAsset;
@class INSAeFilterCloudData;
@interface INSFiltersInfoInterface : NSObject
- (instancetype) init NS_UNAVAILABLE;
@end

@interface INSEffectFilterInfo : INSFiltersInfoInterface
- (instancetype) init NS_UNAVAILABLE;
- (void)setBlurLevel:(int)val;
- (void)setBlurSize:(float)val;
- (void)setDownSamplingFactor:(float)val;
@end

@interface INSBlurBackgroundFilterInfo : INSEffectFilterInfo
- (instancetype) init;
- (void)setIterationCount:(int)val;
@end

typedef NS_ENUM(NSInteger, INSGaussianBlurDirection) {
    INSGaussianBlurDirectionBIDIRECTION = 1,
    INSGaussianBlurDirectionHORIZONTAL = 2,
    INSGaussianBlurDirectionVERTICAL = 3,
};

@interface INSGaussianFilterInfo : INSEffectFilterInfo
- (instancetype) init;
- (void)setIterationCount:(int)val;
- (void)setBlurDirection:(INSGaussianBlurDirection)val;
@end

typedef NS_ENUM(NSInteger, INSRadialBlurType) {
    INSRadialBlurTypeROTATION = 1,
    INSRadialBlurTypeSCALE = 2,
};

@interface INSRadialBlurFilterInfo : INSEffectFilterInfo
- (instancetype) init;
- (void)setCenter:(CGSize)val;
- (void)setBlurType:(INSRadialBlurType)val;
- (void)setAmount:(int)val;
@end

typedef NS_ENUM(NSInteger, INSCopyMode) {
    INSCopyModeNONE = 0,
    INSCopyModeDIRECTLY_COPY = 1,
    INSCopyModeDOUBLEBUFFER_COPY = 2,
};

typedef NS_ENUM(NSInteger, INSImageTransferType) {
    INSImageTransferTypeAUTO = 0,
    INSImageTransferTypeAHARDWAREBUFFER = 1,
    INSImageTransferTypeCVPIXELBUFFER = 2,
    INSImageTransferTypeCPUMEM = 10,
};

typedef NS_ENUM(NSInteger, INSAlgoAccelType) {
    INSAlgoAccelTypeAUTO = 0,
    INSAlgoAccelTypeVULKAN = 1,
    INSAlgoAccelTypeMETAL = 2,
    INSAlgoAccelTypeOPENCL = 3,
    INSAlgoAccelTypeCPU = 10,
};

@interface INSColorAdjustmentFilterInfo : INSFiltersInfoInterface
- (instancetype) init NS_UNAVAILABLE;
- (void)setCopyMode:(INSCopyMode)val;
- (void)setImageTransferType:(INSImageTransferType)val;
- (void)setAlgoAccelType:(INSAlgoAccelType)val;
@end

@interface INSCartoonFilterInfo : INSColorAdjustmentFilterInfo
- (instancetype) init;
- (void)setCartoonSize:(float)val;
@end

@interface INSColorRestorationUnderWaterFilterInfo : INSColorAdjustmentFilterInfo

- (instancetype) init;
- (void)setLutPath:(NSString*)lutPath;
- (void)setBalance:(float)balance;
- (void)setStrength:(float)strength;
- (void)setIsPanorama:(BOOL)isPanorama;

@end

//std::string lut_path;
//float balance;
//float strength;
//bool isPanorama;
typedef NS_ENUM(NSInteger, INSProcessType) {
    INSProcessTypeIMAGE = 1,
    INSProcessTypeVIDEO = 2,
};
typedef NS_ENUM(NSInteger, INSColorPlusMode) {
    INSColorPlusModeHDR_DENOISE = 1,
    INSColorPlusModeHDR = 2,
    INSColorPlusModeDENOISE = 3,
};
typedef NS_ENUM(NSInteger, INSColorPlusVersion) {
    INSColorPlusVersionV1 = 1,
    INSColorPlusVersionV2 = 2,
};
@interface INSColorPlusFilterInfo : INSColorAdjustmentFilterInfo
- (instancetype) init;
- (void)setProcessType:(INSProcessType)val;
- (void)setProcessMode:(INSColorPlusMode)val;
- (void)setVersion:(INSColorPlusVersion)val;
@end



/// @brief LutFilterInfo
/// @attention If you need updateFilter Intensity, you also need setLutData; may be this way not good
///            because I do not known you whether change LutFilter rather than only change the Intensity
@interface INSLutFilterInfo : INSFiltersInfoInterface
- (instancetype) init;
- (void)setLutData:(NSData *)val;
- (void)setIntensity:(float) val;
- (void)setLuttag:(NSString*) val;
@end


/// @brief INSLogLutFilterInfo This Lut is different from LutFilter that LutFilter/INSLogLutFilter can exist at the same time
@interface INSLogLutFilterInfo : INSFiltersInfoInterface
- (instancetype) init;
- (void)setLutData:(NSData *)val;
- (void)setIntensity:(float) val;
- (void)setLuttag:(NSString*) val;
@end



typedef NS_ENUM(NSInteger, INSNativeBytedFilterType) {
	// 磨皮
	INSNativeBytedFilterTypeSmooth,
	// 美白
	INSNativeBytedFilterTypeWhite,
	// 锐化
	INSNativeBytedFilterTypeSharp,
	// 瘦脸
	INSNativeBytedFilterTypeDeformOverall,
	// 大眼
	INSNativeBytedFilterTypeDeformEye,
	// 鼻翼
	INSNativeBytedFilterTypeDeformNose,
};

typedef NS_ENUM(NSInteger, INSNativeBytedFilterMakeupLevel) {
	INSNativeBytedFilterMakeupLevelPro = 0,
	
	INSNativeBytedFilterMakeupLevelLite,
};


/// @brief INSNativeMetalBytedFilterPair
@interface INSNativeMetalBytedFilterPair : NSObject
@property (nonatomic, assign) INSNativeBytedFilterType type;
@property (nonatomic, assign) float intensity;
-(void)setFilterType:(INSNativeBytedFilterType)type intensity:(float)intensity;
@end


/// @brief NativeMetalBytedFilterInfo
@interface INSNativeMetalBytedFilterInfo : INSFiltersInfoInterface
-(instancetype) init;
/// SetFilter need this
-(void)setBytedFilterPipeline:(bool)usePipeline;
-(void)setBytedFilterSingleMode:(bool)singleMode;
-(void)setBytedFilterColdStartNum:(int)coldStartNum;
/// UpdateFilter need this
-(void)setBytedFilterMakeupLevel:(INSNativeBytedFilterMakeupLevel)makeupLevel;
-(void)setBytedFilterTypeInfos:(NSArray<INSNativeMetalBytedFilterPair *> *)infos;
-(void)setBytedFilterRefresh:(bool)refresh;
@end

typedef NS_ENUM(NSInteger, INSNativeSystemColorAdjustmentFilterType) {
    // 亮度 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeBrightness,
    // 对比 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeContrast,
    // 饱和 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeSaturation,
    // 高光 (0,100)
    INSNativeSystemColorAdjustmentFilterTypeHighLight,
    // 阴影 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeShadow,
    // 色温 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeColorTemperature,
    // 色调 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeTone,
    // 锐化 (0,100)
    INSNativeSystemColorAdjustmentFilterTypeSharpness,
    // 曝光 (-100,100)
    INSNativeSystemColorAdjustmentFilterTypeExposure
};

@interface INSNativeSystemColorAdjustmentFilterPair : NSObject
@property (nonatomic, assign) INSNativeSystemColorAdjustmentFilterType type;
@property (nonatomic, assign) float intensity;
-(void)setFilterType:(INSNativeSystemColorAdjustmentFilterType)type intensity:(float)intensity;
@end

@interface INSNativeSystemColorAdjustmentFilterInfo : INSFiltersInfoInterface
- (instancetype) init;
-(void)setFilterInfoArray:(NSArray<INSNativeSystemColorAdjustmentFilterPair *> *)infos;
@end


@interface INSColorPlusProFilterInfo : INSColorAdjustmentFilterInfo
- (instancetype) init;

///color plus 3.0 .ins model path
- (void)setModelIDPathList:(NSArray<INSModelIDPath*>*) modelIDPathList;

///lut file path
- (void)setLutPath:(NSString*)val;

///frame interval to calculate lut range [1, N]
- (void)setLutFrameInterval:(int)val;

///if true turn on ltm, else turn off ltm. default true
- (void)setLocalContrast:(bool)val;

///当导出全景图时，全景图缝线纹理发送给算法过滤器，则需要过滤器用户手动调用该接口，以消除导出全景图视频中的彩色差缝。默认关闭
- (void)setPanoramaTexture:(bool)val;

///lut filter Intensity, default 1.0
- (void)setIntensity:(float)val;

///localcontrastPro's  strength(new Ltm, aka bcv::ColorPlus), range (0, 1)
///default strength is 0.7
- (void)setLocalContrastStrength:(float)val;
@end

@interface INSSingleFrameDenoiseFilterInfo : INSColorAdjustmentFilterInfo
- (instancetype) init;

/// set filter's area,set it bigger,more area affected
/// radius  normally, set it times of 10,such as 10,20,30.... . default 10
- (void)setRadius:(int)val;

///to distinguish local area is  useful detail or noise. set it bigger, get more blur effects
///it ranges   0.00001 ~ 0.1. default set 0.0001
- (void)setEpsilon:(double)val;

///down sampling scale, default is 10
///should positive
- (void)setScale:(int)val;

///get video's all iso value
- (void)setThreeARawData:(INSExtraAAAData*)threeARawdata;
@end

@interface INSMirrorInfo : INSFiltersInfoInterface
-(instancetype) init;
@end

// 左右镜像，同INSMirrorInfo
@interface INSMirrorXInfo : INSFiltersInfoInterface
-(instancetype) init;
@end

@interface INSMirrorYInfo : INSFiltersInfoInterface
-(instancetype) init;
@end

//绕Z轴旋转90度
@interface INSRotateZInfo : INSFiltersInfoInterface
//ratio：宽高比
-(instancetype) initWithRatio:(float) ratio Degree:(float) degree;
@end

//非全景Z轴旋转任意度
@interface INSNonPanoRollAngleInfo : INSFiltersInfoInterface
//ratio：宽高比
-(instancetype) initWithRatio:(float) ratio Degree:(float) degree;
@end

@interface INSBasketballHighlightsFilterInfo : INSFiltersInfoInterface
-(instancetype) init;

/// 是否开启缩放
- (void) setDisable: (bool) val;
/// 是否竖屏
- (void) setVertical: (bool) val;
/// 视频原始宽度、高度
- (void) setWidth: (int) width setHeight: (int) height;
/// 进球时间
- (void) setGoalTime: (double) goal_time;
/// 篮球坐标数组
- (void) setball: (INSiPhoneTrackInfoData*) ball;
/// 篮筐坐标数组
- (void) setBasket: (INSiPhoneTrackInfoData*) basket;
/// 普通缩放（以篮筐为中心）时的缩放倍数，默认为 2
- (void) setDefaultZoom : (double) defaultZoom;
/// 缩放时间，单位为 ms，默认为 1000（普通缩放下为 1000）
- (void) setZoomTime : (int) zoomTime;
/// 进球前、后缩放平滑时间（由原始大小扩展到缩放大小的时间），单位为 ms，默认为 500
- (void) setZoomSmoothTime : (int) zoomSmoothTimeBefore After : (int) zoomSmoothTimeAfter;
/// 极致追球下的缩放倍数，默认为 5.0
- (void) setBallTrackerZoom : (double) ballTrackerZoom;
/// 极致追球下缩放回退倍数，默认为 1.0
- (void) setBallTrackerZoomAfter : (double) ballTrackerZoomAfter;
/// 缩放类型，默认为 0
/// 0：自动识别判断
/// 1：普通缩放，以篮筐为中心
/// 2：极致追球，以篮球为中心
- (void) setZoomTrackerCenterType : (int) zoomTrackerCenterType;
@end

@interface INSTiltShiftBlurFilterInfo : INSFiltersInfoInterface
-(instancetype) init;
@end

@interface INSOverlayInfo : INSFiltersInfoInterface
- (instancetype)init;
@end

@interface INSNumberPlateBlurringFilterInfo : INSFiltersInfoInterface
- (instancetype) init;
- (void) setIntensity:(float)val;
- (void) setDetectGapFrames:(int)frames;
- (void) setBlurDistance:(float)dis;
//- (void) setModelDir:(NSString*)modelDir;
-(void) setModelIDPathList:(NSArray<INSModelIDPath*>*) modelIDPathList;
- (void) setDebugCachePath:(NSString*)debugPath;
@end

@interface INSBmgRealSmartMotionBlurInfo : INSColorAdjustmentFilterInfo
- (instancetype)init;
/// 默认值 1.0
- (void)setBlurStrength:(float)val;
/// 默认值 1.0
- (void)setBlurThreshold:(float)val;
/// 宽高比是否是2:1
- (void)setPano:(bool)val;
@end

@interface INSPlaneAffineTransformInfo : INSFiltersInfoInterface
- (instancetype)init;
/// 默认值 0.0
- (void)setStartMediaTimeMs:(float)val;
/// 默认值 0.0
- (void)setEndMediaTimeMs:(float)val;
/// json配置文件
- (void)setJsonFilePath:(NSURL *)val;
@end


@interface INSITMFilterInfo : INSColorAdjustmentFilterInfo
- (instancetype)init;
/// 默认值1.0，对比原来的 colorplusLutStrength 变量
- (void)setLTMStrength:(float)val;
@end


@interface INSFiltersInfo : NSObject
/// 滤镜信息数组
@property (nullable, nonatomic, strong) NSMutableArray<INSFiltersInfoInterface *> *infos;
/// 是否强制重新创建滤镜
@property (nonatomic) bool recreate;
/// 美颜滤镜校验文件信息
@property INSBELicenseHelper *lisHelper;

@end

typedef NS_ENUM(NSInteger, INSColorType) {
    INSColorTypeAutoadjust = 0,  // 自动
    INSColorTypeExposure = 1,    // 曝光
    INSColorTypeBrilliance = 2,  // 先明度
    INSColorTypeHighlights = 3,  // 高光
    INSColorTypeShadows = 4,     // 阴影
    INSColorTypeContrast = 5,    // 对比度
    INSColorTypeBrightness = 6,  // 亮度
    INSColorTypeBlackpoint = 7,  // 黑点
    INSColorTypeSaturation = 8,  // 饱和度
    INSColorTypeVibrance = 9,    // 自然饱和度
    INSColorTypeWarmth = 10,     // 色温
    INSColorTypeTint = 11,       // 色调
    INSColorTypeDefinition = 12, // 清晰度
    INSColorTypeIsPanoTexture = 13, // 导出2:1全景时设置
};

typedef NS_ENUM(NSInteger, INSColorAdjustMediaType) {
    INSColorAdjustMediaTypeImage = 0,       // 图片
    INSColorAdjustMediaTypeVideo = 1,       // 视频
};

typedef NS_ENUM(NSInteger, INSColorAdjustModeType) {
    INSColorAdjustModeTypeFullAuto = 0,       // 全自动
    INSColorAdjustModeTypeSemiAuto = 1,       // 半自动
    INSColorAdjustModeTypeFullManual = 2,     // 全手动
};

@interface INSColorAdjustFilterInfo : INSColorAdjustmentFilterInfo

// 调色图片只需默认构造
-(instancetype)init;

// 调色视频 强制要求 文件尾构造 这里需要传入open过后的文件尾 可以复用
-(nullable instancetype)initWithVideoAsset:(INSVideoAsset*)videoAsset;

-(nullable instancetype)initWithCloudAsset:(INSCloudAsset*)cloudAsset;

// 设置模式
-(void)setMode:(INSColorAdjustModeType)modeType;

// 设置视频or图片模式
-(void)setMediaType:(INSColorAdjustMediaType)mediaType;

// 设置调色信息
-(void)setColorValue:(INSColorType)colorType value:(int)value;

@end

typedef INSFiltersInfo INSFiltersInfoReq;


@interface INSRefreshFilter : NSObject

/// 强制刷新美颜帧次数 设置范围[0,5]
/// 建议：free capture 因为根据陀螺仪数据计算 可能出现闪大小脸 设置成5
///      其他仅仅发生一次变化的 设置成1即可
@property (nonatomic) int refreshBytedFilterNum;

@end


@interface INSBmgSDRToHDR10Info : INSColorAdjustmentFilterInfo

- (instancetype)init;
- (void)setLutPath:(NSString*)lutPath;
- (void)setUseForPreviewRender:(BOOL)useForPreviewRender;
@end

@interface INSBmgBlockDenoiseFilterInitInfo : NSObject
@property(nonatomic) INSImageTransferType imageTransferType;
@property(nonatomic) INSAlgoAccelType algoAccelType;
@property(nonatomic, copy) NSString* isoSingleMappingStr;
@property(nonatomic, copy) NSString* isoBlockMappingStr;
- (instancetype) init NS_UNAVAILABLE;
- (instancetype)initWithImageTransferType:(INSImageTransferType)imageTransferType algoAccelType:(INSAlgoAccelType)algoAccelType isoSingleMappingStr:(NSString*)isoSingleMappingStr isoBlockMappingStr:(NSString*)isoBlockMappingStr;
@end

/// INSBmgBlockDenoiseFilterInfo有两个用途，对bmg多帧降噪滤镜进行创建和更新
/// 创建滤镜时，配置方法需要全部调用
/// 更新滤镜时，只需setIsPlaying
@interface INSBmgBlockDenoiseFilterInfo : INSFiltersInfoInterface
- (instancetype)init;
- (void)setInitInfo:(INSBmgBlockDenoiseFilterInitInfo *)initInfo;
- (void)setVideoAsset:(INSVideoAsset*)videoAsset;                   // 其实只是为了获取AAA数据
- (void)setIsPlaying:(bool)isPlaying;

@end

@interface INSSkySegmentationInfo : INSFiltersInfoInterface
- (instancetype)init;
- (instancetype)initWithFgPath:(NSString *)fgPath bgPath:(NSString *)bgPath cachePath:(NSString *)cachePath;
@property(nonatomic, readonly, copy) NSString *fgPath;
@property(nonatomic, readonly, copy) NSString *bgPath;
@property(nonatomic, readonly, copy) NSString *cachePath;
@property(nonatomic) float skyAlpha;
@property(nonatomic) double colorAdjustFg;
@property(nonatomic) double colorAdjustBg;
@property(nonatomic) double effectStartTimeMs;
@end

@interface INSDePurpleFringeFilterInitInfo : NSObject
@property(nonatomic) INSImageTransferType imageTransferType;
@property(nonatomic) INSAlgoAccelType algoAccelType;
- (instancetype) init NS_UNAVAILABLE;
- (instancetype)initWithImageTransferType:(INSImageTransferType)imageTransferType algoAccelType:(INSAlgoAccelType)algoAccelType;
@end

@interface INSDePurpleFringeFilterInfo : INSFiltersInfoInterface
- (instancetype)init;
- (void)setInitInfo:(INSDePurpleFringeFilterInitInfo *)initInfo;
// 预览只用LR 所以这里默认设置LR APP输入必须是LR
- (BOOL)setModelIdList:(NSArray<INSModelIDPath*>*)paths cameraName:(NSString *)cameraName;
- (void)setUseFastInfer:(bool)useFastInfer;
- (void)setEnableDetectOptimization:(bool)enableDetectOptimization;
- (void)setEnableDebugPrint:(bool)enableDebugPrint;
- (void)setEnableAsyncPreview:(bool)enableAsyncPreview;
- (void)triggerDetectOnceManualy;
- (void)triggerRefreshAsyncPreview;
- (void)setThreeARawData:(INSExtraAAAData*)threeARawdata;

@end

@interface INSAeFaceInfo : INSFiltersInfoInterface

// 人脸检测模型，需要在预览时根据宽高不同设置模型
// 宽>高:043882d3
// 高>宽:1d684150
// 高=宽:21dc696c
//@property (nonatomic, copy) NSString *modelPath;
//// 同上述指定的model文件的hash, 如"043882d3"
//@property (nonatomic, copy) NSString *versionStr;

// 模型上云后，versionStr在OC写死了，如果模型更新时需要注意。
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;

// INSAsset beispstaticData
@property(nonatomic) INSBeispStaticData* staticData;

// INSAsset beispDynamicData
@property(nonatomic) INSBeispDynamicData* dynamicData;

// metadata
@property(nonatomic) int aeState;
@property(nonatomic) int evmapLevel;

// 编码宽高
@property (nonatomic) int encodeWidth;    // 默认1920
@property (nonatomic) int encodeHeight;   // 默认1080
// 视频宽高
@property (nonatomic) int inputWidth;     // 默认2880
@property (nonatomic) int inputHeight;    // 默认2880
@property (nonatomic) double fps;         // 默认30.0
// offset，没有版本要求
@property (nonatomic, copy) NSString* offset;

// p3滤镜云素材需要获取的所有数据, 详情看 https://arashivision.feishu.cn/wiki/GDj3wEGiWiXm6ekqeRwcCEfln0f
@property (nullable, nonatomic, strong) INSAeFilterCloudData *cloudData;
// 异步加速
@property (nonatomic) BOOL isAnsync;
- (instancetype) init;
// 修改参数后调用，会修改cpp层的内容
- (void) commitParams;

@end

// 支持两种方式
// 1. 预处理对象，状态为使用keyFrame已分析，此时已包含全部风格，无需设置风格结果
// 2. 预处理对象快速初始化，使用本地序列化的Cache得到的单一风格结果，作为预处理加载参数，使用该风格作为效果输出
@interface INSUnderWaterColorFilterInfo : INSColorAdjustmentFilterInfo

- (instancetype)init;
// 加载预处理组件默认参数
- (void)setUnderWaterPrecompution:(INSUnderWaterPrecompution2*)underWaterPrecompution;
// 设置效果风格
- (void)setRecentStyleResult:(INSRecentStyleResult*)recentStyleResult;
// 该接口参数只在状态1情况下有效，单一风格加载，无需切换index，再次设置对应风格即可
- (void)setSelectIndex:(int)index;
// 设置强度
- (void)setTotalStrength:(float)totalStrength;
// 定位效果，输出图片
- (void)setDebugPath:(NSString*)debugPath;

@end

@interface INSBeautyFaceFilterInfo : INSColorAdjustmentFilterInfo

- (instancetype)init;
//模型上云保留接口
@property (nullable, nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;

//美颜模型根路径
@property (nullable, nonatomic) NSString* beautyModelPath;

// Ae滤镜以后，beauty的人脸不启用，复用Ae人脸结果,默认false
@property (nonatomic) BOOL isAeUsed;

// 调色盘图片
@property (nullable, nonatomic) NSString* paletteImgPath;
// 肤色参考数据文件
@property (nullable, nonatomic) NSString* skin_ref_database_path;
// 3A数据
@property (nullable, nonatomic) INSExtraAAAData* extraAAAData;
// 首帧时间戳
@property (nonatomic) double firstFrameStamp;
// 算法需要知道是否外部交换过主码流视频轨道,主码流视频轨0对应vin0 视频轨1对应vin4
@property (nonatomic) BOOL isExchange;
// 帧率
@property (nonatomic) float fps;
// 云文件配置
@property (nonatomic) BOOL isCloud;
// 用户存在seek行为时，更新滤镜将isSeek值设置为true
@property (nonatomic) BOOL isSeek;
// 美颜异步开关，提升渲染帧率
@property (nonatomic) BOOL isAsync;
// 修改参数后调用，会修改cpp层的内容
- (void) commitParams;

@end


NS_ASSUME_NONNULL_END
