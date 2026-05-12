//
//  INSRenderSessionResultKey.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/30.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

typedef NSString* INSRenderResultKey;

/**
 * @brief 预览进入新的clip
 * value see {@link INSPreviewNewClipRes }
 */
extern INSRenderResultKey kINSRenderResultKeyEnterNewClip;

/**
 * @brief 预览进入转场区间
 * value see {@link INSPreviewCutsceneClipRes }
 */
extern INSRenderResultKey kINSRenderResultKeyEnterTransform;

/**
 * @brief 预览正在向Source上传数据
 * value see {@link INSSampleGroupRes}
 */
extern INSRenderResultKey kINSRenderResultKeySourceOnFrame;

/**
 * @brief 深度追踪每帧数据
 * value see {@link INSDeepTrackerResultReq}
 */
extern INSRenderResultKey kINSRenderResultKeyTrackerResult;

/**
* @brief 深度追踪总数据
* value see {@link INSDeepTrackerResultReq}
*/
extern INSRenderResultKey kINSRenderResultKeyTrackerResults;

/**
 * @brief 快拍时间戳
 * value is NSNumber<double>
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordTimestamp;

/**
 * @brief 快拍帧数据
 * value is  {@link INSSampleGroup}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordTargetSample;

/**
 * @brief X4新快拍，控制模式切换中
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionModeChanging;

/**
 * @brief X4新快拍，控制模式切换完成
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionModeChanged;

/**
 * @brief X4新快拍，	360环绕动画执行完成
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionSurroundFinish;

/**
 * @brief X4新快拍，    180left环绕动画执行完成
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionSurround180LeftFinish;

/**
 * @brief X4新快拍，    180Right环绕动画执行完成
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionSurround180RightFinish;


/**
 * @brief X4新快拍，    小行星旋转环绕动画执行完成
 * value is  {@link INSSuperRecordSnapInteractionModeChange}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapInteractionAsteroidRotateFinish;


/**
 * @brief X4新快拍，环视360的进度，[0, 1]
 * value is  {@link double in NSNumber}
 */
extern INSRenderResultKey kINSRenderResultKeySuperRecordSnapPanoramicViewProgress;



/**
 * @brief X4 新快拍 后导出序列化数据返回
 * value is {@link }
 */
extern INSRenderResultKey kINSREnderResultKeySuperRecordSnapData;

/**
 * @brief
 * value is  {@link INSPointModel}
 */
extern INSRenderResultKey kINSRenderResultKeyLookHerePoint;

/**
 * @brief
 * value is NSValue<CGPoint>
 */
extern INSRenderResultKey kINSRenderResultKeyScreenPoint;

/**
 * @brief
 * value is {@link INSPanGestureInstanceRes}
 */
extern INSRenderResultKey kINSRenderResultKeyPanGestureInstance;

/**
 * @brief
 * value is {@link INSPinchGestureInstanceRes}
 */
extern INSRenderResultKey kINSRenderResultKeyPinchGestureInstance;

/**
 * @brief
 * value is {@link INSFreeCaptureRes}
 */
extern INSRenderResultKey kINSRenderResultKeyFreeCaptureModelStates;

/**
 * @brief 导出进入一个新的clip，此时需要配置Render等渲染环境的信息，Req与配置预览模式相同
 * value is {@link INSExportNewClipRes}
 */
extern INSRenderResultKey kINSRenderResultKeyExporterNewClip;

extern INSRenderResultKey kINSRenderResultKeyExporterNewPlaneClip;
/**
 * @brief 导出进入转场区间，此时需要配置支持转场的配置信息; 导出的转场不需要球模型；故无需配置RenderModelType与防抖
 * value is {@link INSExportCutsceneClipRes }
 *
 ```swift
 let prevRenderModelType = INSRenderModelType.default()
 let nextRenderModelType = INSRenderModelType.default();
 request.setRender(kINSRenderRequestKeySetRenderModelType, value: nextRenderModelType)
 subRequest.setRender(kINSRenderRequestKeySetRenderModelType, value: prevRenderModelType)
 request.setRender(kINSRenderRequestKeySetFilters, value: nextClipFilersInfo)
 subRequest.setRender(kINSRenderRequestKeySetFilters, value: prevClipFilersInfo)
 
 ```
 */

extern INSRenderResultKey kINSRenderResultKeyExporterTransform;

/**
 * @brief 获取当前render model中存在的滤镜名称
 * value is{@link NSMutableArray }
 */
extern INSRenderResultKey kINSRenderResultKeyGetFiltersName;

/**
 * @brief 滤镜功能相关错误返回值Key [FIXME C++的ErrorCode怎么和OC的ErrorCode一一对应]
 * value is{@linkINSRenderErrorCode}
 */
extern INSRenderResultKey kINSRenderResultKeyFiltersError;

/**
 * @brief 渲染Render相关错返回值key
 * value is{@link INSRenderErrorCode}
 */
extern INSRenderResultKey kINSRenderResultKeyRenderError;

/**
 * @brief deeptracker相关错返回值key
 * value is{@link INSRenderErrorCode}
 */
extern INSRenderResultKey kINSRenderResultKeyTrackerError;

/**
 * @brief 美摄相关错返回值key
 * value is{@link INSNvsEffectCoreError in the form of NSNumber}
 */
extern INSRenderResultKey kINSRenderResultKeyNvfilterError;

/**
 * @brief 当前帧渲染完成通知
 * value is{ true/false }
 */
extern INSRenderResultKey kINSRenderResultKeyOnFrameComplete;

/**
 * @brief 当前帧视角相关信息
 * value is{@link INSCameraControlRes}
 */
extern INSRenderResultKey kINSRenderResultKeyOnFrameCameraControl;

/**
 * @brief 当前的render的info信息
 * value is{@link INSRenderInfoRes}
 */
extern INSRenderResultKey kINSRenderResultKeyOnFrameRenderInfo;

/**
 * @brief 获取截图
 * value is{@link UIImage}
 */
extern INSRenderResultKey kINSRenderResultKeyGetSnapshot;

/**
 * @brief 获取fov/distance
 * value is {@link INSFovDistanceReq}
 */
extern INSRenderResultKey kINSRenderResultKeyGetFovDistance;

/**
 * @brief 返回 move to center 的结果
 * value NSNumber is bool
 */
extern INSRenderResultKey kINSRenderResultKeyGetMoveToCenterStatus;

/**
 * @brief 返回预览和导出将要渲染每帧的信息
 * value is {@link INSVideoSampleGroupTimeInfo}
 *
 * 废弃 内部执行autofov的取值
 */
//extern INSRenderResultKey kINSRenderResultKeyVideoSampleGroupTimeInfo;

/**
 * @brief 返回 广角图片缩放左右滑动是否出界
 * value NSNumber is bool
 */
extern INSRenderResultKey kINSRenderResultKeyGetPlaneImageScaleOutOfBoundHorizontally;


/**
 * @brief 返回 rect & 以及 map 到球面上的点
 * value is {@link INSVideoSampleGroupTimeInfo}
 */
extern INSRenderResultKey kINSRenderResultKeyGetRectSpherePoint;
/**
 * @brief 相机开始直播返回结果
 * value NSError
 */
extern INSRenderResultKey kINSRenderResultKeyInstaCameraLiveStartError;

/**
 * @brief 相机结束直播返回结果
 * value NSError
 */
extern INSRenderResultKey kINSRenderResultKeyInstaCameraLiveStopError;
/**
 * @brief 透传bmg渲染信息，见
 * value is {@link INSRenderStateRes}
 */
extern INSRenderResultKey kINSRenderResultKeyRenderState;

/**
 * @brief 返回设置的freefootage分段结果
 * value is {@link INSFreeFootageSegmentRes}
 */
extern INSRenderResultKey kINSRenderResultKeyFreeFootageSegmentModelStates;

/**
 * @brief 返回当前渲染帧使用的虚拟云台数据
 * value is {@link NSData}
 */
extern INSRenderResultKey kINSRenderResultKeyVirtualGimbalInfoForCurrentFrame;


