//
// Created by wenxing fan on 2023/6/16
//

#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

//typedef NS_ENUM(NSInteger, INSSceneType) {
//    INSSceneTypeFlashingGraffiti = 0,       // 光电涂鸦小程序
//    INSSceneTypeRoadFlow = 1,               // 马路延时小程序
//    INSSceneTypeRacingGame = 2,             // 赛车游戏小程序
//    INSSceneTypePanoSkySegmentation = 3,    // 天空分割（全景）小程序
//    INSSceneTypeSimilarityCut = 4,          // 匹配转场小程序
//    INSSceneTypeShadowClone = 5,            // 移动分身小程序
//    INSSceneTypeFlyLapse = 6,               // 穿梭延时小程序
//    INSSceneTypeCineLapse = 7,              // 穿梭延时串烧小程序
//    INSSceneTypeMoveScene = 8,              // 移形换影小程序
//    INSSceneTypeStopMotion = 9,             // 定格动画小程序
//    INSSceneTypeStopMotionTwo = 10,         // 定格动画串烧小程序
//    INSSceneTypeSplitJump = 11,             // 穿梭跳小程序
//    INSSceneTypeTimeShift = 12,             // AI移动延时小程序
//    INSSceneTypeStopMotionStand = 13,       // 人偶定格动画小程序
//    INSSceneTypePhotoBigBoom = 100,         // 图片大爆炸
//    INSSceneTypeVideoBigBoom = 101,         // 视频大爆炸
//    INSSceneTypeFLOWNormal = 102,           // FLOW常规场景
//    INSSceneTypeFLOWPackage = 103,          // FLOW模型包下载场景
//    INSSceneTypeAutoPanoCut = 104,          // 全景自动剪辑
//    INSSceneTypeAutoPanoCut_MONTAG = 105,   // montage wav
//    INSSceneTypeBatchDownloadModelWhenCompile = 106,  // 打包机上批量下载的，运行中也可获取
//    INSSceneTypeAutoClipV3 = 110,
//};

typedef NS_ENUM(NSInteger, INSAlgorithmType) {
    INSAlgorithmTypeFlashingGraffiti = 0,       // 光电涂鸦小程序
    INSAlgorithmTypeRoadFlow = 1,               // 马路延时小程序
    INSAlgorithmTypeRacingGame = 2,             // 赛车游戏小程序
    INSAlgorithmTypePanoSkySegmentation = 3,    // 天空分割（全景）小程序
    INSAlgorithmTypeSimilarityCut = 4,          // 匹配转场小程序
    INSAlgorithmTypeShadowClone = 5,            // 移动分身小程序
    INSAlgorithmTypeFlyLapse = 6,               // 穿梭延时小程序
    INSAlgorithmTypeCineLapse = 7,              // 穿梭延时串烧小程序
    INSAlgorithmTypeMoveScene = 8,              // 移形换影小程序
    INSAlgorithmTypeStopMotion = 9,             // 定格动画小程序
    INSAlgorithmTypeStopMotionTwo = 10,         // 定格动画串烧小程序
    INSAlgorithmTypeSplitJump = 11,             // 穿梭跳小程序
    INSAlgorithmTypeTimeShift = 12,             // AI移动延时小程序
    INSAlgorithmTypeStopMotionStand = 13,       // 人偶定格动画小程序
    INSAlgorithmTypePhotoBigBoom = 14,         // 图片大爆炸
    INSAlgorithmTypeVideoBigBoom = 15,         // 视频大爆炸
    INSAlgorithmTypeFLOWNormal = 16,           // FLOW常规场景
    INSAlgorithmTypeFLOWPackage = 17,          // FLOW模型包下载场景
    INSAlgorithmTypeAutoPanoCutFont = 18,      // 全景自动剪辑
    INSAlgorithmTypeAutoPanoCut_MONTAG = 19,   // montage wav
    INSAlgorithmTypeAutoClipV3 = 20, //autoclip v3

    INSAlgorithmTypeAutoEditor = 21, //DeepAutoEditor
    INSAlgorithmTypeTimeFlip = 22, //无线循环
    INSAlgorithmTypeAutoEditorV3GeneralBackend = 23, //相册页分析
    INSAlgorithmTypeFaceDetect = 25, //人脸检测
    INSAlgorithmTypeWaveBeat = 26, //鼓点音乐
    INSAlgorithmTypeAutoBGM = 27, //推荐音乐
    INSAlgorithmTypeColorPlus = 28, //色彩增强
    INSAlgorithmTypeImageDenoise = 29, //jpg降噪
    INSAlgorithmTypeAIDenoise = 30, // AI降噪
    INSAlgorithmTypeImageTag = 31, //image tag
    INSAlgorithmTypeSelfiesStick = 32, //隐藏自拍杆
    INSAlgorithmTypeAIFlow = 33,    //aiflow
    INSAlgorithmTypeCollageDance = 34, //透明人
    INSAlgorithmTypeRemovePerson = 35, //路人移除
    INSAlgorithmTypeBigMan = 36, //巨人跳跃
    INSAlgorithmTypeNumberPlateDetect = 37, //车牌
    INSAlgorithmTypeStopMotionNew = 38, //定格动画
    INSAlgorithmTypeMultiTargetTracker = 39, //多目标追踪
    INSAlgorithmTypePanoDector = 40, //pano detector
    INSAlgorithmTypeHeroFollow = 41, //主角追踪
    INSAlgorithmTypeStandMotionHead = 42, //StandMotionHead
    INSAlgorithmTypeSingleTracker = 44, //单目追踪
    INSAlgorithmTypeRoiDetector = 45, // ROI
    INSAlgorithmTypeAutoFrame = 46, //自动成片
    INSAlgorithmTypePeopleDetect = 47, //人物检测
    INSAlgorithmTypeFaceExpression = 48, //人脸检测
    INSAlgorithmTypeSkySegRatioChecker = 50, //INSSkySegRatioChecker
    INSAlgorithmTypeSkeletonTracker = 51,   //INSSkeletonTracker
    INSAlgorithmTypeAutoPanoCutTotalFrontAnalyze = 52, //INSAutoPanoCutTotalFrontAnalyze
    INSAlgorithmTypeSaliencyTracker = 53, //INSSaliencyTracker
    INSAlgorithmTypeColorPro = 54,  //ColorPlusPro
    INSAlgorithmTypeAIFlowV2Preview = 55, //aiflow2预览模型
    INSAlgorithmTypeAIFlowV2Export = 56, //aiflow2导出模型
    INSAlgorithmTypeAIFlowV22Export = 57, //aiflow2.2导出模型
    INSAlgorithmTypeAIFlowV22ExportMNN = 58, //aiflow2.2导出模型(mnn), bcv层ios13等低版本算子需要使用mnn模型, 对应bva模型id会同时映射coreml和ins模型，要做过滤
    INSAlgorithmTypeHeroFollowV2 = 59,
    INSAlgorithmTypeAPEI = 60, // APEI
    INSAlgorithmTypeEditorV35 = 61, // tc4平面3.5算法
    INSAlgorithmTypeUnderWaterColor = 62,  // AI仿色水下色彩模型
    INSAlgorithmTypeAutoExpoosure = 63, // AE算法
	INSAlgorithmTypeDeFringe = 64,
    INSAlgorithmTypeAIFlowV24Export = 65, //aiflow2.4导出模型
    INSAlgorithmTypeAIFlowV24ExportMNN = 66, //aiflow2.4导出模型(mnn), bcv层ios13等低版本算子需要使用mnn模型,
    INSAlgorithmTypeBeautyFace = 68,    // 人脸美颜
};

@interface INSSingleModel : NSObject

@property (nonatomic) unsigned int memory;                         // 内存
@property (nonatomic, copy) NSString* name;                              // 最新模型名称
@property (nonatomic, copy) NSString* compatibleName;                    // 兼容模型名称

@end

@interface INSModelInfo : NSObject

@property (nonatomic) int modelID;                                      // 模型 ID
@property (nonatomic, strong) INSSingleModel* __nullable mnnModel;      // mnn 模型
@property (nonatomic, strong) INSSingleModel* __nullable coremlModel;   // coreml 模型

@end

@interface INSModelIDPath : NSObject

@property (nonatomic) int modelID;                               // 模型 ID
@property (nonatomic, copy) NSString* modelPath;                       // 模型路径，路径的格式需为绝对路径 “***/***/abc.ins”，路径的最后保证无 "/"

@end

@interface INSModelIDPathInfo : NSObject

@property (nonatomic) int modelID;                               // 模型 ID
@property (nonatomic) NSArray<NSString*>* modelPath;             // 模型路径，路径的格式需为绝对路径 “***/***/abc.ins”，路径的最后保证无 "/"

@end

//@interface INSSceneModelMatcher : NSObject
//
//- (NSArray<INSModelInfo*>*) getModelInfo:(INSSceneType) sceneType;
//
//@end

@interface INSAlgorithmModelMatcher : NSObject
- (NSArray<INSModelInfo*>*) getModelInfo:(INSAlgorithmType) algorithmType;
+ (void)useEncryptedModelsEnable:(BOOL) enable;

@end

NS_ASSUME_NONNULL_END



