//
//  INSRenderRequestKeys.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/30.
//  Copyright © 2023 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>

typedef NSString* INSRenderRequestKey;

/**
 * @brief 设置RenderModelType
 * value see { @link INSRenderModelTypeReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetRenderModelType;


/**
 * @brief 更新RenderModelType
 * value see { @link INSRenderModelTypeReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeyUpdateRenderModelType;


/**
 * @brief 设置Stabilizer对象，以支持防抖
 * value see {@link INSStabilizerReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetStabilzier;

/**
 * @brief 更新默认的基准方向，所谓的基准方向，就是根据offset算出来的一个矩阵向量，所有的方向变换都是基于此。一般无需配置这个属性，只有当一些特殊的业务需求中，需要把默认方向改掉，则可以通过这个key进行配置，使用INSRenderModelCameraFaceReq构造一个Number即可
 * PS: 你可以通过INSRenderModelType. defaultCameraFace 来获取默认基准方向.
 * value see {@link INSRenderModelCameraFaceReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetCameraFace;

/**
 * @brief 开始追踪
 * value see {@link INSDeepTrackerStartReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeyStartTrack;

/**
 * @brief 停止追踪
 * value see {@link @(true)}
 */
extern INSRenderRequestKey kINSRenderRequestKeyStopTrack;

/**
 * @brief 配置滤镜信息
 * value see {@link INSFiltersInfoReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFilters;

/**
 * @brief 转场后处理滤镜信息
 * value see {@link INSFiltersInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetCompositePostFilters;

/**
 * @brief 配置预览模式下的转场信息，包括使用的转场特效
 * value see {@link INSCutsceneClipReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetTransformParam;

/**
 * @brief 配置预览模式下source处理帧数据的模式
 * value see {@link NSNumber<INSSourceQueueMode> }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSourceQueueMode;

/**
 * @brief 配置普通全景动画
 * value see {@link INSMultiConvertAnimationReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetMultiConvertAnimation;

/**
 * @brief 配置转场全景动画（预览）
 * value see {@link INSPanoTransPlusAnimation}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPanoTransAnimation;

/**
 * @brief 配置转场全景动画（导出）
 * value see {@link INSPanoTransPlusAnimation}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPanoTransAnimationExportHead;
extern INSRenderRequestKey kINSRenderRequestKeySetPanoTransAnimationExportTail;

/**
 * @brief 配置请求打点数据信息
 * value see {@link INSLookHerePointReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetLookHerePointReqInfo;

/**
 * @brief 配置请求点数据的屏幕坐标信息，请求一次，会一直返回，知道有发送停止请求
 * value see {@link INSScreenPointReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetScreenPointReqInfo;

/**
 * @brief 配置请求恢复打点的状态
 * value see {@link INSRecoverLookHerePointStateReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetRecoverLookHerePointStateInfo;

/**
 * @brief 配置将当前坐标移动到中心
 * value see {@link INSMoveToCenterReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetScreenPointMoveToCenter;

/**
 * @brief 配置停止请求返回屏幕点
 * value see {@link true}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetStopScreenPointReq;

/**
 * @brief 滑动手势的配置
 * value see {@link INSPanGestureInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPanGestureInfo;

/**
 * @brief 缩放手势的配置
 * value see {@link INSPinchGestureInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPinchGestureInfo;

/**
 * @brief freeCapture开启
 * value see {@link INSFreeCaptureSetting}
 */
extern INSRenderRequestKey kINSRenderRequestKeyFreeCaptureStart;

/**
 * @brief freeCapture关闭
 * value see {@true}
 */
extern INSRenderRequestKey kINSRenderRequestKeyFreeCaptureStop;

/**
 * @brief 更新freeCapture滑块的ratio
 * value see {@double in NSNumber}
 */
extern INSRenderRequestKey kINSRenderRequestKeyFreeCaptureSetRatio;

/**
 * @brief 重力感应的配置
 * value see {@link INSGravitySensingInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetGravitySensingInfo;

/**
 * @brief 通知session屏幕朝向改变
 * value see {@link UIInterfaceOrientation  in NSNumber }
 */
extern INSRenderRequestKey kINSRenderRequestKeyNotifyUIInterfaceOrientationChange;

/**
 * @brief 分离陀螺仪方向的配置
 * value see {@link INSSplitVerticalDirectionInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSplitVerticalDirectionInfo;

/**
 * @brief MultiView配置
 * value see {@link INSMultiviewInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeySetMultiView;


/**
 * @brief Delete Filters 删除滤镜
 * value see {@link INSFiltersInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeyDeleteFilters;

/**
 * @brief Find Filters 查找现有的滤镜
 * value see {@link INSFiltersInfoReq }
 */
extern INSRenderRequestKey kINSRenderRequestKeyFindFilters;

/**
 * @brief 针对切视角等画面剧烈变化、而产品不希望出现奇怪效果的场景，清空预览滤镜的历史帧信息（如果有），当前仅支持运动模糊
 * value : see {@link bool in NSNumber}
 */
extern INSRenderRequestKey kINSRenderRequestKeyClearFiltersHistory;

/**
 * @brief 配置eyePoints，传递一个 eyePoint 数组过来
 * value see {@link INSEyePoint}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetEyePoints;

/**
 * @brief 配置fov,distance,aspect
 * value see {@link INSFovDistanceReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFovDistance;

/**
 * @brief 配置 orientation
 * value see {@link INSQuaternionReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetOrientation;

extern INSRenderRequestKey kINSRenderRequestKeySetOrientationAfterGravitySensing;

/**
 * @brief 配置 preRoll
 * value see {@link INSPreRollReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPreRoll;

/**
 * @brief 配置 yaw
 * value see {@link INSYawReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetYaw;

/**
 * @brief 配置 pitch
 * value see {@link INSPitchReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPitch;

/**
 * @brief 配置 fov
 * value see {@link INSFovReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFov;

/**
 * @brief 配置 distance
 * value see {@link INSDistanceReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetDistance;

/**
 * @brief 配置 aspect
 * value see {@link INSAspectReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetAspect;

/**
 * @brief 配置 extra rotate
 * value see {@link INSExtraRotateReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetExtraRotate;

/**
 * @brief 配置 renderView size
 * value see {@link INSRenderViewSizeReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetNotifyRenderViewSizeChange;

/**
 * @brief 截图功能
 * value see {@INSSnapshotInfoReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSnapshot;

/**
 * @brief 设置 LOGO
 * value see {@INSSetLogoInfoReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetLogoInfo;



/**
 * @brief 关闭 LOGO
 * value void
 */
extern INSRenderRequestKey kINSRenderRequestKeyCloseLogoInfo;


/**
 * @brief 设置 InstaPano 图片播放
 * value INSInstaPanoInfoReq
 */
extern INSRenderRequestKey kINSRenderRequestKeySetInstaPano;

/**
 * @brief 设置 FlatPano X2长宽度画面
 * value INSFlatPanoInfoReq
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFlatPano;

/**
 * @brief 设置 FrameListener
 * value see {@INSDailyDisplayListenerReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetListenerReq;

/**
 * @brief 设置播放的fps，会降低刷新频率(onRender)（理论最高上限是60fps，可以控制下限，比如15fps之类）
 * value NSNumber, int类型
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPlayFpsReq;

/**
 * @brief 配置转场滤镜信息
 * value see {@link INSFiltersInfoReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetTransitionFilters;

/**
 * @brief 刷新一帧动画数据
 * value : NSNumber
 * true 表示刷新，false 表示不刷新
 */
extern INSRenderRequestKey kINSRenderRequestKeySetRefreshCurrentFrameAnimation;

/**
 * @brief 配置广角图片缩放平移
 * value : see {@link INSPlaneImageScaleInfo}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetPlaneImageScaleInfo;

/**
 * @brief 重置广角图片缩放frame
 * value 不需参数
 */
extern INSRenderRequestKey kINSRenderRequestKeyResetPlaneImageScaleFrame;

/**
 * @brief 配置删除Convert动画
 * value 不需参数
 */
extern INSRenderRequestKey kINSRenderRequestKeySetDeleteMultiConvertAnimation;

/**
 * @brief 配置录屏模式（是否回传帧、回传fps、现实时间还是mediaTime）
 * value : see {@link INSSuperRecordModeInfo}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordModeInfo;

/**
 * @brief 配置高帧率视频的丢帧模式
 * value : see {@link INSFpsSelectInfo}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFpsSelectInfo;

/**
 * @brief 配置录屏比例信息（大小窗rect、小窗是否显示）
 * value : see {@link INSSuperRecordAspectInfo}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordAspectInfo;

/**
 * @brief 配置快拍是否显示小窗，用于开始/结束录制，不必再全量配置kINSRenderRequestKeySetSuperRecordAspectInfo
 * value : see {@link bool in NSNumber}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordHideFlatPanoSmallWindow;
/**
 * @brief 配置录屏水印
 * value : see {@link INSSuperRecordWaterMark}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordWaterMark;

/**
 * @brief X4新快拍，快拍 filter return sample 模式
 * value : see {@link INSSuperRecordMode}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordGetSampleMode;

/**
 * @brief X4新快拍，初始化
 * value : see {@link INSSuperRecordSnapConfig}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapConfig;

/**
 * @brief X4新快拍，切换视角控制模式
 * value : see {@link NSNumber<INSSuperRecordSnapInteractionMode>}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapInteractionMode;

/**
 * @brief X4新快拍，配置摇杆速度
 * value : see {@link INSSuperRecordSnapJoystickStatus}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapJoystickStatus;


/**
 * @brief X4新快拍，播放/暂停
 * value : see {@link INSSuperRecordSnapJoystickStatus}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapChangeState;


/*
 * @brief X4新快拍，销毁快拍snap
 * value : see {@link true}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapDestory;


/*
 * @brief 快拍优化 支持app 设置 pitch 值给快拍动画 ｜ rad 弧度
          设置这个值之后会在所有的前进/主角/180/360环绕中生效
 * value : see {@float in NSNumber}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapAppSetPitch;



/**
 * @brief 强制刷新字节滤镜
 * value : see {@link INSRefreshFilter}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetRefreshFilter;

/*
 * @brief 设置投影类型
 * value : see {@link INSProjectionTypeReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetProjectionType;


/**
 * @brief X4新快拍 录制导出模式
 * value : see {@link INS}
 */

extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSnapChangeRecordingState;



/**
 * @brief X4 新快拍是否平滑Zoom
 *  value : see {true/false}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSuperRecordSmoothZoom;


/**
 * @brief TC2 设置水平矫正器
 *  value : see {@link INSHorizontalCorrector}
 */

extern INSRenderRequestKey kINSRenderRequestKeySetHorizontalCorrector;

/**
 * @brief 设置旋转任意角度
 *  value : see {@link INSRotateAnyAngleParam}
 */

extern INSRenderRequestKey kINSRenderRequestKeySetRotateAnyAngle;

/**
 * @brief 一键旋转90度
 *  value : NSNumber
 */

extern INSRenderRequestKey kINSRenderRequestKeySetRotate90Degree;

/**
 * @brief 继承更新rendermodel前的一键旋转90度
 *  value : bool
 */

extern INSRenderRequestKey kINSRenderRequestKeyRemainRotate90Degree;

/**
 * @brief 相机开始直播
 *  value : see {@link INSInstaCameraLiveParam}
 */

extern INSRenderRequestKey kINSRenderRequestKeyCameraStartLive;

/**
 * @brief 相机关闭直播
 *  value : void
 */

extern INSRenderRequestKey kINSRenderRequestKeyCameraStopLive;

/**
 * @brief 相机打开直方图
 *  value : see {@link INSInstaCameraHistogramParam}
 */

extern INSRenderRequestKey kINSRenderRequestKeyCameraStartHistogram;

/**
 * @brief 相机手动更新直方图
 *  value : 当选择手动更新模式时使用
 */

extern INSRenderRequestKey kINSRenderRequestKeyCameraUpdateHistogram;

/**
 * @brief 相机关闭直方图
 *  value : void
 */

extern INSRenderRequestKey kINSRenderRequestKeyCameraStopHistogram;


/**
 * @brief 屏幕上的点转换成球面上的点
 *  value : see {@link INSHorizontalCorrector}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetRectTransfromSpherePoint;



/**
 * @brief 球面上的点转换成屏幕上的框
 *  value : see {@link INSHorizontalCorrector}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSpherePointTransfromRect;



/**
 * @brief 将fov曲线工具设置下去
 *  value : see {@link INSFovInterpCurveTool}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetOmniPaniniFovInterpCurve;

/**
 * @brief 设置请求以当前视角为基础的
 * value : see {@link INSFreeFootageSegmentSetting}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetFreeFootageSegment;

/**
 * @brief 设置虚拟云台相关参数
 * value : see {@link INSVirtualGimbalReq}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetVirtualGimbal;

/**
 * @brief 加载拼接cache
 * value : see {@link INSSitcherMapDataCache}
 */
extern INSRenderRequestKey kINSRenderRequestKeySetSitcherMapDataCache;
