//
//  INSDisplayConfigManager.h
//  INSCoreMedia
//
//  Created by pengwx on 2019/11/22.
//  Copyright © 2019 insta360. All rights reserved.
//

#import <INSCoreMedia/INSDisplay.h>
#import <INSCoreMedia/INSFovInterpCurveTool.h>

NS_ASSUME_NONNULL_BEGIN


@interface INSDisplayValue : NSObject<NSSecureCoding>

//单位：角度
@property(nonatomic, readonly)float xFov;
//取值范围0-800
@property(nonatomic, readonly)float distance;
/// #@note 写成 NSNumber 是因为 app 希望如果没有主动赋值是一个 nil
@property(nonatomic, nullable, readonly)NSNumber* modelAlpha;

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithXFov:(float)xFov distance:(float)distance;
-(instancetype)initWithXFov:(float)xFov distance:(float)distance modelAlpha:(NSNumber*)modelAlpha;

@end


@interface INSDisplayConfig : NSObject

@property(atomic, strong)INSDisplay *display;
@property(nonatomic, strong)INSDisplayValue *defaultValue;
@property(nonatomic, strong)INSDisplayValue *minValue;
@property(nonatomic, strong)INSDisplayValue *maxValue;

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithDisplay:(INSDisplay*)display defaultValue:(INSDisplayValue*)value minValue:(INSDisplayValue*)min maxValue:(INSDisplayValue*)max;
-(INSDisplayValue*)displayValueFromRatio:(float)ratio;
-(float)ratioFromDisplayValue:(INSDisplayValue*)value;

@end


@interface INSDisplayConfigManager : NSObject

/// 只读，用来判断是否重构播放页面
@property(nonatomic, readonly)BOOL useNewPlayPage;

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithDisplayConfigs:(NSArray<INSDisplayConfig*>*)configs;

/// 重构新页面的初始化函数
/// - Parameters:
///   - curveConfigs: 每个比例、畸变条件的曲线配置值
///   - defaultConfigs: 每个比例、畸变下的默认视角（即没有编辑数据的时候，播放页进入这个比例的视角
///   - configs: 所有档位的视角配置信息
-(instancetype)initWithFovInterCurveConfigs:(NSArray<INSFovInterCurveConfig*>*)curveConfigs displayDefaultConfig:(NSArray<INSDisplayConfig*>*)defaultConfigs displayConfigs:(NSArray<INSDisplayConfig*>*)configs;
-(INSDisplayConfig* _Nullable)displayConfigWithDisplay:(INSDisplay*)display;
-(INSDisplayValue* _Nullable)displayDefaultValueWithDisplay:(INSDisplay*)display;
-(INSDisplayValue* _Nullable)displayValueWithDisplay:(INSDisplay*)display fromDisplay:(INSDisplay*)fromDisplay fromeDisplayValue:(INSDisplayValue*)displayValue;
//新重构播放页曲线
-(INSDisplayValue* _Nullable)displayNewCurveDefaultValueWithDisplay:(INSDisplay*)display;

//获取内部构建的曲线工具
-(INSFovInterpCurveTool*) getFovInterpCurveToolWithDisplay:(INSDisplay*)display;

@end

NS_ASSUME_NONNULL_END
