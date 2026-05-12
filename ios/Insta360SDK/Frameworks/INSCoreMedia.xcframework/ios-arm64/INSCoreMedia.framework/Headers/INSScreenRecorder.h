//
//  INSScreenRecorder.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/5/18.
//  Copyright © 2017年 insta360. All rights reserved.
//

//
//  INSScreenRecorder.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/5/18.
//  Copyright © 2017年 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import "INSRenderProtocol.h"
#import "INSScreenTrackerRecorderDelegate.h"
#import "INSEulerModel.h"
#import "INSLookHerePoint.h"
//#import "INSPointInRecorder.h"
#import "INSFovInterpCurveTool.h"
#import "INSProjectionInfoOffset.h"



///@#brief: 手势调整接口 app从convert里面取数据组成timepos用的是srcTimeMs
///         但是我们从recorder里面取数据 使用的是srcProgressTimeMs 如果两者存在差别 就会导致取出的数据存在差异
#define EPSILON_DOUBLE (1e-2)

typedef NS_ENUM(NSInteger, INSRecorderType){
    INSRecorderTypeFreecapture,
    INSRecorderTypeTracking,
    INSRecorderTypeFreecaptureJumpcut,
    INSRecorderTypeTrackingJumpcut,
    INSRecorderTypeAutoPanoEditTracking,
    INSRecorderTypeGyroFilter,
    INSRecorderTypeAPEI
};

NS_ASSUME_NONNULL_BEGIN

@class INSMediaPos;
@class INSProjectionInfo;
@class INSDisplay;
@class INSDisplayConfigManager;
@class INSScreenRecorderModel;
@class INSEulerModel,PBScreenRecorder;

@interface INSScreenRecorder : NSObject<INSRenderProtocol, INSScreenTrackerRecorderDelegate, NSSecureCoding, NSCopying, NSMutableCopying>

- (instancetype) initWithDisplay:(INSDisplay*)display minStartTimestamp:(double)startTimestamp maxEndTimestamp:(double)endTimestamp reachEndTimestamp:(void(^_Nullable)(double endTimestamp))block;

-(instancetype)initWithJsonDictionary:(NSDictionary*)dic;
-(NSDictionary*)serializeJsonDictionary;

/// 旧追踪/freecapture 接口保留
- (void) startRecord;
- (void) stopRecord;

/**
 丢弃小于时间戳timestamp的数据
 @param timestamp 时间戳
 */
- (void) discardHeaderDataWithTimestamp:(double)timestamp;

/**
 丢弃大于时间戳timestamp的数据
 @param timestamp 时间戳
 */
- (void) discardTailDataWithTimestamp:(double)timestamp;

- (void) resetStartTimestamp:(double)timestamp;

/**
 * 如果内部第一个数据大于此时间，会重复第一个数据到这个时间
 */
- (void) expandHeaderDataWithTimestamp:(double)srcTimeMs;
/**
 * 如果内部最后一个数据小于此时间，会重复最后一个数据到这个时间
 */
- (void) expandTailDataWithTimestamp:(double)srcTimeMs;

- (void) addRecorder:(INSScreenRecorder*)recorder;
- (void) addRecordModel:(INSScreenRecorderModel*)model;

/**
 有记录的帧数
 @return 数量
 */
- (NSInteger) timestampCount;

/// 查询获取视角信息
- (INSProjectionInfo* _Nullable) findProjectionInfo2:(INSMediaPos*)mediaPos;
- (INSProjectionInfo* _Nullable) findProjectionInfo3:(INSMediaPos*)mediaPos;
- (INSProjectionInfo* _Nullable) findProjectionInfo:(double)timestamp;
- (INSProjectionInfo* _Nullable) findOriginProjectionInfo:(double)timestamp;

- (INSScreenRecorderModel* _Nullable) findRecorderModel:(double)timestamp;
- (INSScreenRecorderModel* _Nullable) getRecorderAtIndex:(int)index;

- (void)resetXFov:(float)fov;
- (void)resetDistance:(float)distance;
/// pitch is (-M_PI / 2)
- (void)resetOrientationToBottom;


/// 以欧拉角参数修改当前持有的视角信息，弧度制，如果传入nil，则该分量不被修改
/// @param yaw 偏航角 number with double value，传入nil表示维持原值，对pitch、roll的配置遵循相同规则
/// @param pitch 俯仰角
/// @param roll 旋转角
/// @param relative 是否是相对值，如果设置为YES，会在原始值的基础上，加上设置的相对值；如果设置为NO，则这里设置的值会设置为
- (void)resetOrientationWithYaw:(NSNumber * _Nullable)yaw pitch:(NSNumber * _Nullable)pitch roll:(NSNumber * _Nullable)roll relative:(BOOL)relative;

/// 转换track得到的model数据，包括追踪框大小
/// @param dstXFov 转换后的fov
/// @param dstDistance  转换后的distance
/// @param dstAspect  转换后的aspect， aspect为宽/高
/// @param srcAspect track时使用的aspect， aspect为宽/高
-(void)trackerModelResetDstXFov:(float)dstXFov dstDistance:(float)dstDistance dstAspect:(float)dstAspect srcAspect:(float)srcAspect;

/// @brief app想要修正整段追踪数据，需要传当前mediaPos下的视角给到sdk sdk根据当前时刻的视角做整段偏移
/// @param curProjectInfo 调整的 ProjectInfo
/// @param curMediaPos 调整的时戳
- (void) adjustRecorderData:(INSProjectionInfo *)curProjectInfo mediaPos:(INSMediaPos *)curMediaPos;




/// @brief 获取手势叠加realXFov的偏移量 ， 该值会每次随着app的adjustpich手势累加 ,是基于recorder偏移数据 非屏幕偏移数据
- (double) getIncrementRealXFovRecorderDeg;


///@brief app整体应用偏移到到所有recored值 用于app清零偏移或者是复制后整段应用偏移,是基于recorder偏移数据 非屏幕偏移数据
///@param incrementRealXFovDeg realFov 增量
///@param manager             映射工具
///@param display             当前屏幕的 display
- (void) resetIncrementRealXFovRecorderDeg:(double)incrementRealXFovRecorderDeg
                      displayConfigManager:(INSDisplayConfigManager*)manager
                             ScreenDisplay:(INSDisplay*)display;


///@brief app可以将之前的Orientation(yaw/pinch/roll)清0 恢复到最原始的状态
- (void)resetOrientationWithProjectInfoOffset;


///@brief app调整pinch手势带来的偏移量 平台组会将cur和last fov/distance 换算成realXFov 再叠加偏移计算
///       ⚠️ 这个接口只会调整pinch手势的值 且会修改原始数据
///@param curProjectInfo 结束点的projectInfo
///@param lastProjectInfo 开始点的projectInfo
///@param manager             映射工具
///@param display             当前屏幕的 display
- (void) adjustFovDistanceWithProjectionInfo:(INSProjectionInfo*)curProjectInfo
                             lastProjectInfo:(INSProjectionInfo*)lastProjectInfo
                        displayConfigManager:(INSDisplayConfigManager*)manager
                               ScreenDisplay:(INSDisplay*)display
                                    mediaPos:(INSMediaPos*)mediaPos;

- (void) adjustFovDistanceWithProjectionInfo2:(INSProjectionInfo*)curProjectInfo
                             lastProjectInfo:(INSProjectionInfo*)lastProjectInfo
                        displayConfigManager:(INSDisplayConfigManager*)manager
                               ScreenDisplay:(INSDisplay*)display
                                    mediaPos:(INSMediaPos*)mediaPos NS_SWIFT_NAME(adjustFovDistance2(curProjectInfo:lastProjectInfo:manager:display:mediaPos:));

///@brief app调整pan手势带来的偏移量 平台组会计算cur和last yaw/roll/pitch的偏移量 再get数据的时候添加上这个偏移量
///         ⚠️ 这个接口只会调整pan手势的值 且不会修改原始数据
///@param curProjectInfo 结束点的projectInfo
///@param lastProjectInfo 开始点的projectInfo
- (void) adjustOrientationWithProjectionInfo:(INSProjectionInfo*)curProjectInfo lastProjectInfo:(INSProjectionInfo*)lastProjectInfo;



///@brief  计算出在 recorder 的比例下需要新增的 realXFov
///@note   比如说我们 recorder 记录的数据是 9:16 的，用户此时切换到了 1:1 进行手势缩放，
///        此时我们需要调整fov ，那么我们在手势结束后会得到一个当前1：1 的 realXFov 增量
///        但是这个增量不能直接叠加到 recorder 上去，所以需要转换成 recorder 的比例下应该新增的realXFov
///        然后重新计算 recorder 中的数据。
+(double)calculateRecorderIncrementRealXFovWithScreenIncrementRealXFov:(double)incrementRealXFov
                                                  displayConfigManager:(INSDisplayConfigManager*)manager
                                                       recorderDisplay:(INSDisplay*)recorderDisplay
                                                         screenDisplay:(INSDisplay*)screenDisplay
                                                       recorderXFovDeg:(double)recorderXFovDeg
                                                   recorderDistance800:(double)recorderDistance800;


+ (BOOL)isEqualVector:(GLKVector3)vector1 toVector:(GLKVector3)vector2 withEpsilon:(float)epsilon;

+ (double)zeroIfNearZero:(double)value epsilon:(double)epsilon;

+ (double)zeroIfNearZero:(double)value;

+ (INSProjectionInfoOffset *)zeroIfNearZeroOffset:(INSProjectionInfoOffset*)offset epsilon:(double)epsilon;

///@brief screenRecorderWithDisplay 通过传入当前屏幕的display和manager 将当前的数据默认的数据转换成屏幕比例下的screenRecorder 上去
///       主要用于切比例、开关去畸变等等场景下使用
///@param display 屏幕的display 里面记录了比例/是否去畸变等等信息
///@param manager 目前新页面里面记录了所有的比例曲线 可以通过display 获取对应的曲线工具 ｜ 也可以将某个point在不同比例的曲线上转换
///@return INSScreenRecorder 返回一个deepCopy的recorder 非当前的数据recorder
- (INSScreenRecorder*) screenRecorderWithDisplay:(INSDisplay*)display displayConfigManager:(INSDisplayConfigManager*)manager;






/// 将 INSScreenRecorderModel 转换为 INSEulerModel 的函数，供App导出编辑数据给PC使用
/// @param aspect - width / height
- (NSMutableArray <INSEulerModel*>*) GetEulerByScreenRecorder:(float)aspect;

/// @brief 针对一些明显不可能存在旧数据的场景(比如虚拟云台数据) 我们直接设置为V2 防止每次都强制映射曲线
- (void)setRecorderVersionV2;

/// @brief version优化版本 现在我们默认生成的是version2 如果是旧播放页生成的INSScreenRecoreder 需要手动设置成version1
- (void)setRecorderVersionV1;


/// 深度追踪支持结合打点数据，将打点数据加入 INSScreenRecorder
//- (void) addLookHerePointsToRecorderModels:(NSArray<INSPointInRecorder*>*) pointInRecorders;

@property (nonatomic) INSRecorderType recorderType;                                         //录制类型
@property (nonatomic) BOOL disableFilter;                                                   //默认为NO，为YES时会不使用滤波
@property (nonatomic) BOOL disableDisplayConfigManager;                                     //函数是否关闭INSDisplayConfigManager配置的值来对当前recorder的fov，distance进行转换，默认值NO，即不关闭转换
@property (atomic, strong) INSDisplay* display;
@property (nonatomic, readonly) double duration;                                            //原始时长， 单位：毫秒ms
@property (nonatomic, readonly) double startTimestamp;                                      //开始视频帧时间戳， 单位：毫秒ms
@property (nonatomic, readonly) double endTimestamp;                                        //结束视频帧时间戳， 单位：毫秒ms
@property (nonatomic,strong, readonly, nullable) INSProjectionInfo *frontProjectionInfo;
@property (nonatomic,strong, readonly, nullable) INSProjectionInfo *backProjectionInfo;
@property (nonatomic, copy, nullable) NSString *uniqueId;
@property (nonatomic, copy, nullable) NSString *anyContent;
@property (nonatomic, strong) INSProjectionInfoOffset *projectInfoOffset;                   //ProjectInfo的偏移
@property (nonatomic) BOOL asNormal;                                                        // 是否作为普通视角，默认值是false
@property(nonatomic)BOOL enableSmooth;                                                      // 是否开启平滑处理， 默认YES

- (id)awayFromCenterHandleData;

- (NSArray<INSScreenRecorderModel *> *)getAllRecorderModels;
- (void)addRecorderModels:(NSArray<INSScreenRecorderModel *> *)screenRecorderModel;



/// @return (x,y,z) -> (yaw, pitch, roll)
+ (GLKVector3)eulerAngleFromQuaternion:(GLKQuaternion)quat;

/// @param euler (yaw, pitch, roll)
+ (GLKQuaternion)quaternionFronEulerAngle:(GLKVector3)euler;

/// 转换为PB对象
- (PBScreenRecorder *)convertPBObjct;

/// 从PB对象创建实例
+ (nullable INSScreenRecorder *)screenRecorderWithPBObjct:(PBScreenRecorder *)pbRecorder;

/// PB序列化转换方法
- (nullable NSData *)toDirectPBData;

/// PB反序列化转换方法
+ (nullable INSScreenRecorder *)createFromPBData:(NSData *)data;

/// 转换为子类 PB 对象（供基类调用）
- (void)convertSubclassToPBRecorder:(PBScreenRecorder *)pbRecorder;

/// 从 PB 对象设置子类字段（供基类调用）
- (BOOL)setSubclassDataFromPBRecorder:(PBScreenRecorder *)pbRecorder;

@end

NS_ASSUME_NONNULL_END
