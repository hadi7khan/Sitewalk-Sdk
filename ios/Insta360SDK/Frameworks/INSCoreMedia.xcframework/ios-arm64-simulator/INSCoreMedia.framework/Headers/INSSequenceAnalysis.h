//
//  INSSequenceAnalysis.h
//  INSCoreMedia
//
//  Created by  Moonstar on 2022/11/2.
//  Copyright © 2022 insta360. All rights reserved.
//

// 该文件本来应该是没有被用到的，但是在线显示时长没有办法封装到大川哥的文件里。
// 所以重新启用。但是注释掉离线的相关接口，避免歧义。
#import "INSiPhoneGyroData.h"

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

//typedef NS_ENUM(NSInteger, INSSequenceAnalysisMode)
//{
//    INSSequenceAnalysisModeUrl        =  1,   /// 离线识别URL
//
//    INSSequenceAnalysisModeGyroData   =  2,   /// 离线识别Gyro
//
//    INSSequenceAnalysisModeOnline     =  3,   /// 在线识别
//};
//
//
//
//@interface INSSequenceResult : NSObject<NSCoding, NSCopying, NSMutableCopying>
//
//@property(nonatomic) double startTimeMs;   // 开始时间
//
//@property(nonatomic) double endTimeMs;     // 结束时间
//
//@property(nonatomic) int magnification;    // 抽帧倍数
//
//@end


@interface INSSequenceAnalysis : NSObject


- (instancetype) init;

/// @brief 向底层喂入两个视频帧之间的gyro数据
/// @param gyro - 两帧之间每次获取到陀螺仪数据都必须传入进来
- (void) addGyroItem:(ins_iphone_gyro)gyro;

/// @brief 通过 addGyroItem 添加的数据来执行在线抽帧
/// @return error information
- (NSError*_Nullable) processOnline;

/// @param fps - 视频fps
/// @return 在线抽帧中获取当前录制节点的最终成片时长
- (double) getFinalDuration:(double)fps;

/// @brief release释放资源
- (void) close;

@end


NS_ASSUME_NONNULL_END
