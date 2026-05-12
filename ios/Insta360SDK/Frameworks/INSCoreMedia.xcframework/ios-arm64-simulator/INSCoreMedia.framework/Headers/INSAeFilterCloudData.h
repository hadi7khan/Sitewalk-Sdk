//
//  INSAeFilterCloudData.h
//  INSCoreMedia
//
//  Created by hongva on 2025/4/18.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSAeFilterCloudData_h
#define INSAeFilterCloudData_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
// 前置声明
#ifdef __cplusplus
namespace fcp{
class AeFilterCloudParam;
}
#endif
@class INSAeFilterCloudData;
@class INSAeFilterCloudDynamicData;
@class INSAeFilterCloudFaceInfo;

#pragma mark Class=======INSAeFilterCloudData
/// p3滤镜云素材需要获取的所有数据, 详情看 https://arashivision.feishu.cn/wiki/GDj3wEGiWiXm6ekqeRwcCEfln0f
@interface INSAeFilterCloudData : NSObject
/// 一个 BEISP 静态二进制数据, 一个素材一个
@property (nonatomic) NSData *cloudStaticVec;
/// 文件尾轨道信息
@property (nonatomic, assign) int panoRecordMultiTrackOrder;
/// 动态p3数据Map, 存储了每帧的动态p3数据
/// key: 每帧的srcTime; value: @see INSAeFilterCloudDynamicData
@property (nonatomic, strong) NSMutableDictionary<NSNumber *, INSAeFilterCloudDynamicData *> *dynamicDataMap;
// for cpp
#ifdef __cplusplus
-(void) constructCppAeFilterCloudParam:(fcp::AeFilterCloudParam *) cppCloudParam;
#endif
@end

#pragma mark Class=======INSAeFilterCloudDynamicData
/// 动态p3数据
@interface INSAeFilterCloudDynamicData : NSObject
/// AE 曝光动态二进制数据
@property (nonatomic) NSData *cloudDynamicVec;
/// 人脸识别结果 (数组，可能没有，也可能有多个)
@property (nonatomic, strong) NSMutableArray<INSAeFilterCloudFaceInfo *> *faceInfoVec;
@end

#pragma mark Class=======INSAeFilterCloudFaceInfo
/// 人脸识别结果
@interface INSAeFilterCloudFaceInfo : NSObject
/// cubemap 人脸中心点 x 坐标
@property (nonatomic, assign) double centerPointX;
/// cubemap 人脸中心点 y 坐标
@property (nonatomic, assign) double centerPointY;
/// 人脸宽
@property (nonatomic, assign) int width;
/// 人脸高
@property (nonatomic, assign) int height;
/// 置信度
@property (nonatomic, assign) float confidence;
@end

NS_ASSUME_NONNULL_END

#endif /* INSAeFilterCloudData_h */
