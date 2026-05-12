//
//  INSExporter2AutoExposureParam.h
//  INSCoreMedia
//
//  Created by zhou on 2025/4/22.
//  Copyright © 2025 insta360. All rights reserved.
//

#import "INSExtraMetadata.h"
#import "INSBeispStaticData.h"
#import "INSBeispDynamicData.h"
#import "INSSceneModelMap.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSExporter2AutoExposureParam : NSObject
// 人脸检测模型，需要在预览时根据宽高不同设置模型
// 宽>高:043882d3
// 高>宽:1d684150
// 高=宽:21dc696c
//@property (nonatomic, copy) NSString* modelPath;
//// 同上述指定的model文件的hash, 如"043882d3"
//@property (nonatomic, copy) NSString* debugVersion;

// 模型上云后，versionStr在OC写死了，如果模型更新时需要注意。
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;

// 编码宽高，默认1920x1080, 需要用于确认模型
@property (nonatomic) int encodeWidth;
@property (nonatomic) int encodeHeight;

// 视频宽高
@property (nonatomic) int inputWidth;     // 默认2880
@property (nonatomic) int inputHeight;    // 默认2880
@property (nonatomic) double fps;         // 默认30.0

// INSAsset beispstaticData
@property(nonatomic) INSBeispStaticData* staticData;

// INSAsset beispDynamicData
@property(nonatomic) INSBeispDynamicData* dynamicData;

// metadata
@property(nonatomic) int aeState;
@property(nonatomic) int evmapLevel;

// offset，没有版本要求
@property (nonatomic, copy) NSString* offset;
// AssetInfo.PanoRecordMultiTrackOrder, 默认0
@property (nonatomic) INSPanoRecordMultiTrackOrder panoRecordMultiTrackOrder;

-(instancetype)init;
@end

NS_ASSUME_NONNULL_END
