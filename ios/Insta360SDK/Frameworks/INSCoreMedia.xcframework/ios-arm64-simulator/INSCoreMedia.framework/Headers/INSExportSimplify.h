//
//  INSOffscreenRenderSession.h
//  INSCoreMedia
//
//  Created by 杜孟林 on 2024/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
//#import "INSRenderModelType.h"
#import "INSExportSimplifyExtra.h"
#import "INSProtectorClassify.h"

NS_ASSUME_NONNULL_BEGIN

@class INSExporter2Info;
@class INSExporter2Source;
@class INSDefringeParam;
@protocol INSRExporter2ManagerDelegate;
typedef NS_ENUM(NSInteger, INSOpticalFlowType);
typedef NS_ENUM(NSInteger, INSDisplayType);
typedef NS_ENUM(NSInteger, INSImageLayout);
typedef NS_ENUM(NSInteger, INSStabilizerStabMode);

@interface INSExportSimplify : NSObject

/**
 * 以下所有属性都有默认值，在start之前配置有效
 */
/**
 * 默认宽高： 1920 * 960 （导出画面比例需要为2:1）
 */

@property (nonatomic) int width;
@property (nonatomic) int height;

/**
 * 帧率，默认为视频本身的帧率
 */
@property (nonatomic) double fps;

/**
 * 码率。默认为25 * 1024 * 1024
 */
@property (nonatomic) NSInteger bitrate;

/**
 * 进度回调,错误回调
 */
@property (nonatomic, strong) id<INSRExporter2ManagerDelegate> exportManagedelegate;

/**
 * 消色差: 默认false
 */
@property (nonatomic) BOOL colorFusion;

/**
 * 默认为INSDisplayTypePlaneStitch
 */
@property (nonatomic)INSDisplayType renderType;

/**
 * 防抖模式，默认 INSStabilizerStabModeZDirectional
 */
@property (nonatomic)INSStabilizerStabMode stabMode;
/**
 * 区分动态拼接 、光流拼接、动态拼接一般用于预览，默认为动态拼接。（INSOpticalFlowTypeAiFlow暂不支持）
 * 在选择AI拼接时，需要配置 aiStitchPath参数
 */
@property (nonatomic) INSOpticalFlowType opticalFlowType;
@property (nonatomic) NSString *aiStitchPath;

/**
 * 保护镜
 */
@property (nonatomic) INSOffsetConvertOptions protectType;

/**
 * 默认类型：INSImageLayoutRespective2Images
 */
@property (nonatomic) INSImageLayout imageLayout;

@property (nonatomic) double startTimeMs;
@property (nonatomic) double endTimeMs;

/**
 * 去紫边，性能消耗较大
 */
@property (nonatomic) INSDefringeParam* defringeParam;

/**
 * 降噪
 */
@property (nonatomic) BOOL enableDenoise;

/**
 * 色彩增强, 默认false关闭
 */
@property (nonatomic) BOOL colorPlus;
/**
 * 默认路径：/Documents/com.insta360.asset.video
 */
@property (nonatomic) NSString *assetCachePath;

/**
 * 仅支持导出视频
 */
-(nonnull instancetype)initWithURLs:(nonnull NSArray<NSURL*>*)urls outputUrl:(nonnull NSURL*)outputUrl;

-(nullable NSError*)start;

-(void)cancel;

-(void)shutDown;

@end

NS_ASSUME_NONNULL_END
