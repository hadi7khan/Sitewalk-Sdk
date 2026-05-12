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

typedef NS_ENUM(NSInteger, INSOpticalFlowType);
typedef NS_ENUM(NSInteger, INSDisplayType);
typedef NS_ENUM(NSInteger, INSImageLayout);
@class INSDePurpleFringeFilterInfo;

@interface INSExportImageSimplify : NSObject

/**
 * 以下所有属性都有默认值，在start之前配置有效
 */

/**
 * 默认宽高： 1920 * 960 （导出画面比例需要为2:1）
 */

@property (nonatomic) int width;
@property (nonatomic) int height;



/**
 * 保护镜
 */
@property (nonatomic) INSOffsetConvertOptions protectType;

/**
 * 默认为INSDisplayTypePlaneStitch
 */
@property (nonatomic)INSDisplayType renderType;

/**
 * 区分动态拼接 、光流拼接、动态拼接一般用于预览，默认为动态拼接。INSOpticalFlowTypeAiFlow时需要配置模型路径
 */
@property (nonatomic) INSOpticalFlowType opticalFlowType;
@property (nonatomic) NSString *aiStitchPath;

/**
 * 消色差，默认false
 */
@property (nonatomic) BOOL colorFusion;

/**
 * 默认类型：INSImageLayoutRespective2Images
 */
@property (nonatomic) INSImageLayout imageLayout;

/**
 * 去紫边，性能消耗较大
 */
@property (nonatomic) INSDePurpleFringeFilterInfo* defringeConfig;

/**
 * 色彩增强, 默认false关闭
 */
@property (nonatomic) BOOL colorPlus;

/**
 * 默认路径：/Documents/com.insta360.asset.image
 */
@property (nonatomic) NSString *assetCachePath;

/**
 *  支持远程/本地图片
 */
- (NSError*)exportImageWithInputUrl:(nonnull NSURL *)inputUrl outputUrl:(nonnull NSURL *)outputUrl;

/***
 * 导出HDR图片，仅支持本地图像，要求输出图像数量 >= 3
 */
- (NSError*)exportHdrImageWithInputUrl:(nonnull NSArray<NSURL*> *)inputUrl outputUrl:(nonnull NSURL *)outputUrl;





@end



NS_ASSUME_NONNULL_END
