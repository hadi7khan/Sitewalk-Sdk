//
//  INSExporter2PostSharpenParam.h
//  INSCoreMedia
//
//  Created by zhou on 2025/4/22.
//  Copyright © 2025 insta360. All rights reserved.
//
#import "INSExtraMetadata.h"
#import "INSExtraAAAData.h"
#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSExporter2BeautyFaceParam: NSObject

// 模型上云后，versionStr在OC写死了，如果模型更新时需要注意。
@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;

// 调色盘图片
@property (nullable, nonatomic) NSString* paletteImgPath;
// 肤色参考数据文件
@property (nullable, nonatomic) NSString* skin_ref_database_path;
//美颜模型根路径
@property (nullable, nonatomic) NSString* beautyModelPath;

// 编码宽高，默认1920x1080, 需要用于确认模型
@property (nonatomic) int encodeWidth;
@property (nonatomic) int encodeHeight;

// 视频宽高
@property (nonatomic) int inputWidth;     // 默认2880
@property (nonatomic) int inputHeight;    // 默认2880
@property (nonatomic) double fps;         // 默认30.0

// Asset extraAAAData
@property (nonatomic) INSExtraAAAData* aaaData;
// Asset GetFirstFrameTimeOffsetMs()
@property (nonatomic) double firstFrameTimeOffsetMs;


// offset，没有版本要求
@property (nonatomic, copy) NSString* offset;
// AssetInfo.PanoRecordMultiTrackOrder, 默认0
@property (nonatomic) INSPanoRecordMultiTrackOrder panoRecordMultiTrackOrder;

-(instancetype)init;

@end

NS_ASSUME_NONNULL_END
