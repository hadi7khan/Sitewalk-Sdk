//
//  INSAnalyzeConfigAutoEditorV3.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/21.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSAutoEditorV3.h"
#import "INSAnalyzeConfigBase.h"
#import "INSExtraEditorData.h"
NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAutoEditorV35UserMode) {
    INSAutoEditorUserModeNone = 0,
    INSAutoEditorUserModeBASE = 1,
    INSAutoEditorUserModeVLOG = 2,
    INSAutoEditorUserModeBABY = 3,
    INSAutoEditorUserModeCYCLING = 4,
    INSAutoEditorUserModeRUNNING = 5,
    INSAutoEditorUserModeOUTDOOR = 6,
    INSAutoEditorUserModeSTARRY_NIGHT = 7,
    INSAutoEditorUserModeSKIING = 8,
    INSAutoEditorUserModeSURFING = 9,
    INSAutoEditorUserModePET = 10,
    INSAutoEditorUserModeDRIVING = 11
};

@interface INSAutoEditorV35ModelInfo : NSObject
@property (nonatomic) NSString* mergedDetModelPath;
@property (nonatomic) NSString* sceneryDetModelPath;
@property (nonatomic) NSString* highLightModelPath;
@property (nonatomic) NSString* occlusionModelPath;
@property (nonatomic) NSString* relicModelPath;
@property (nonatomic) NSString* emotionModelPath;
@property (nonatomic) NSString* povModelPath;
@property (nonatomic) NSString* placesModelPath;
@property (nonatomic) NSString* sceneModelPath;
@end

@interface INSAnalyzeConfigAutoEditorV35VideoInfo : NSObject
@property (nonatomic, strong) NSArray<NSString*>* urls;
@property (nonatomic) NSString* videoTag;
@property (nonatomic) int width;
@property (nonatomic) int height;
@property (nonatomic) double fps;
@property (nonatomic) int frame_count;
@property (nonatomic, strong) INSExtraEditorData* extraEditorData;
@property (nonatomic) NSString* rootDir; // file man 需要的根路径，每个视频都有自己的缓存路径
@property (nonatomic) BOOL isCameraVideo; // 是否是机内素材
@property (nonatomic) float speedFactor; // 变速信息
@property (nonatomic) INSAutoEditorV35UserMode userMode; // 用户拍摄类型
@property (nonatomic) int shootingMode; // 拍摄模式
@property (nonatomic) BOOL isVideo; // 是否是平面视频
@property (nonatomic) int majorVer;
@property (nonatomic) int minorVer;
@property (nonatomic) int patchVer;
@end

@interface INSAnalyzeConfigAutoEditorV35 : INSAnalyzeConfigBase

- (instancetype)init;

@property (nonatomic) NSArray<INSAnalyzeConfigAutoEditorV35VideoInfo*> *videoInfos;
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;
@property (nonatomic) int strategyType; // 成片策略 None = 0, FlashbackStory = 2, Story = 3
@property (nonatomic) NSString* rootDir; // 配置信息 和 算法后端结果 保存的根路径
/**
 * v35RunType 参数说明：
 * 0: 普通回忆成片，允许同时传入多个素材
 * 1: 亲子成片，允许同时传入多个素材
 * 2: 高光回放，高光回放只允许传入一个视频素材，和之前的逻辑一样
 */
@property (nonatomic) int v35RunType;
@property (nonatomic) float minDuration; // 时长档位的设置，没有特殊处理就传递默认值30
@property (nonatomic) float maxDuration; // 时长档位的设置，没有特殊处理就传递默认值150，不能传递【-1，-1】
@property (nonatomic) float minChildSectionSize; // 满足最小亲子成片的选段的数量
@property (nonatomic) float minChildDurationS; // 满足最小亲子成片的选段的时长，单位秒

@end


NS_ASSUME_NONNULL_END
