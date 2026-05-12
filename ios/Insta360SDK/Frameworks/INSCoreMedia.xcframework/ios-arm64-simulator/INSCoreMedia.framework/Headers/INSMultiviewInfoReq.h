//
//  INSMultiviewInfoReq.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/25.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSRenderModelType;
@class INSStabilizer;
@class INSFiltersInfo;
@class INSMultipleConverter;
@class INSProjectionTypeReq;
@class INSFovInterpCurveTool;

@interface INSMultiviewSubInfo : NSObject

@property (nonatomic, assign) float subModelFov;                ///  multiview support use diff fov with main
@property (nonatomic, assign) float subModelDistance;           ///  multiview support use diff distance with main
@property (nonatomic, assign) float subModelAspect;             ///  画中画小窗的aspect. 目前所有场景，小窗和大窗的aspect一样。
@property (nonatomic, assign) CGRect subModelLayout;

@property (nonatomic, nonnull, strong) INSRenderModelType *renderModelType;
@property (nonatomic, nonnull, strong) INSStabilizer * stabilizer;
@property (nonatomic, nonnull, strong) INSFiltersInfo *filterInfo;
@property (nonatomic, nonnull, strong) INSMultipleConverter *animation;
@property (nonatomic, nullable, strong) INSProjectionTypeReq *projectionReq;

@end

@interface INSMultiviewInfoReq : NSObject

@property (nonatomic, assign) double multiviewStartTimeMS;
@property (nonatomic, assign) double multiviewEndTimeMS;
@property (nonatomic, assign) double transformStartTimeMS;
@property (nonatomic, assign) double transformEndTimeMS;

///  画中画期间，主窗的aspect，比如16/9下，主窗子窗左右各一半，主窗的aspect为 8/9.0
@property (nonatomic, assign) float mainModelAspect;
/// 默认值 -1，表示不应用，
/// 画中画期间，主窗的xfov
@property (nonatomic, assign) float mainModelFov;
/// 默认值 -1，表示不应用，
/// 画中画期间，主窗的distance
@property (nonatomic, assign) float mainModelDistance;

/// 默认值 -1，表示不应用，主要方便 xfov 转换为 yfov, 
/// 进入画中画前比例,  width/height，比如 9 / 16
@property (nonatomic, assign) float mainModelDefaultAspect;
/// 默认值 -1，表示不应用，
/// 进入画中画前比例下，主窗查表的默认的xfov
@property (nonatomic, assign) float mainModelDefaultFov;
/// 默认值 -1，表示不应用，
/// 进入画中画前比例下，主窗查表的默认的distance
@property (nonatomic, assign) float mainModelDefaultDistance;

@property (nonatomic, assign) CGRect mainModelLayout;

@property (nonatomic) NSArray<INSMultiviewSubInfo*> *subInfos;

/// 强制更新子窗，如果携带无效的渲染模型（如PLANE），session内部会用已有的数据替代，默认false
/// 开放这个参数是因为app在有些场景（比如手势调整小窗视角后，需要更新动画），拿不到完整的渲染模型信息
/// 设置为true时，上层需要保证以下两点，否则会有未定义行为：
/// 1. 传入的INSMultiviewInfoReq数组和INSMultiviewInfoReqsession.subInfos内部已有的数组的大小一致，不一致时会输出错误日志，关键字【multiview vec dimension mismatch】
/// 2. 除了渲染模型（INSMultiviewSubInfo.renderModelType）之外的属性，必须有效
@property (nonatomic, assign) bool forceUpdate;

/**
 * @brief 小窗曲线工具按照产品的比例要求配置
 */
@property (nonatomic, nullable, strong) INSFovInterpCurveTool *fovInterpCurveTool;

@end

NS_ASSUME_NONNULL_END
