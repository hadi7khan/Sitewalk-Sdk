//
//  INSMediaVehical.h
//  INSCoreMedia
//
//  Created by zhangec on 2025/5/28.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

static const int kExtraVehicleDataFrameLen = 95;
static const int kExtraVehicleDataTimeStampLen = 8;
static const int kExtraVehicleDataDashSpeedLen = 1;
static const int kExtraVehicleDataEngineSpeedLen = 4;
static const int kExtraVehicleDataGearPositionLen = 1;
static const int kExtraVehicleDataVehicleTypeLen = 36;
static const int kExtraVehicleDataBrakeStatusLen = 1;
static const int kExtraVehicleDataAccelerateLen = 1;
static const int kExtraVehicleDataDecelerateLen = 1;
static const int kExtraVehicleDataVehicleBendingLen = 1;
static const int kExtraVehicleDataThrottleLen = 1;
static const int kExtraVehicleDataAngleCLen = 1;
static const int kExtraVehicleDataAngleLLen = 2;
static const int kExtraVehicleDataEnvirTempLen = 4;
static const int kExtraVehicleDataEcStateLen = 1;
static const int kExtraVehicleDataFeatureLen = 1;
static const int kExtraVehicleDataTurnSignalLen = 1;
static const int kExtraVehicleDataTireTempLen = 4;
static const int kExtraVehicleDataWeatherLen = 1;
static const int kExtraVehicleDataReserveOilLen = 1;
static const int kExtraVehicleDataTirePressureLen = 2;
static const int kExtraVehicleDataOdoLen = 4;
static const int kExtraVehicleDataRadTempLen = 4;
static const int kExtraVehicleDataDriveModeLen = 1;
static const int kExtraVehicleDataWarningSysLen = 1;
static const int kExtraVehicleDataHornLen = 1;
static const int kExtraVehicleDataLightsLen = 1;
static const int kExtraVehicleDataMsecLen = 8;
static const int kExtraVehicleDataGearIncNotifyLen = 1;
static const int kExtraVehicleDataThrottlePositionLen = 1;
static const int kExtraVehicleDataReserveLen = 100; // 保留字段

@interface INSMediaVehicle : NSObject		

@property (nonatomic) uint64_t timestamp; // 车辆时间戳 单位 s
@property (nonatomic) uint8_t dash_speed; // 机车速度
@property (nonatomic) uint32_t engine_speed; // 发动机转速
@property (nonatomic) uint8_t gear_position; // 机车挡位信息
@property (nonatomic) NSData* vehicle_type; // 机车类型
@property (nonatomic) uint8_t brake_status; // 制动状态
@property (nonatomic) uint8_t accelerate; // 机车加速度
@property (nonatomic) uint8_t decelerate; // 车机减速度
@property (nonatomic) uint8_t vehicle_bending; // 过弯形变
@property (nonatomic) uint8_t throttle; // 气门参数
@property (nonatomic) uint8_t angle_c; // 随动角
@property (nonatomic) uint16_t angle_l; // 机车倾斜角
@property (nonatomic) float envir_temp; // 环境温度
@property (nonatomic) uint8_t ec_state; // 电控状态
@property (nonatomic) uint8_t feature; // 车辆亮点功能
@property (nonatomic) uint8_t turn_signal; // 转向灯状态
@property (nonatomic) float tire_temp; // 轮胎温度
@property (nonatomic) uint8_t weather; // 天气状态
@property (nonatomic) uint8_t reserve; // 剩余油量百分比
@property (nonatomic) uint16_t tire_pressure; // 胎压
@property (nonatomic) uint32_t odo; // 行驶总里程数
@property (nonatomic) float rad_temp; // 水箱温度
@property (nonatomic) uint8_t drive_mode; // 行驶模式
@property (nonatomic) uint8_t warning_sys; // 预警系统
@property (nonatomic) uint8_t horn; // 喇叭工作状态
@property (nonatomic) uint8_t lights; // 灯光工作状态
@property (nonatomic) uint64_t msec; // 当前系统毫秒数
@property (nonatomic) uint8_t gear_inc_notify; // 升挡提醒
@property (nonatomic) uint8_t throttle_position; // 油门开度

@property (nonatomic) NSData* rsv; // reserve
- (instancetype)initWithData:(NSData *)tVehicleData;
@end

NS_ASSUME_NONNULL_END
