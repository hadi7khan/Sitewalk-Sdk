//
//  INSFMGBasketballConfiguration.h
//  INSCoreMedia
//
//  Created by insta360 on 2022/12/8.
//  Copyright © 2022 Moonstar. All rights reserved.
//


#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"


NS_ASSUME_NONNULL_BEGIN


typedef NS_ENUM(NSInteger, INSFMGBasketballTrackerOlineResultState) {
    INSFMGBasketballTrackerOlineResultStateSuccess     =     0,
    INSFMGBasketballTrackerOlineResultStateErrorInput  = -2000,
    INSFMGBasketballTrackerOlineResultStateErrorVaild  = -2001,
    INSFMGBasketballTrackerOlineResultStateErrorTrack  = -2002,
    INSFMGBasketballTrackerOlineResultStateErrorAlgor  = -2003,
    INSFMGBasketballTrackerOlineResultStateErrorMat    = -2004,
};


typedef NS_ENUM(NSInteger, INSFMGBasketballEvent) {
    INSFMGBasketballEventNone           =  -1000,
    INSFMGBasketballEventScore          =  -1001,
    INSFMGBasketballEventLeftTurn       =  -1002,
    INSFMGBasketballEventRightTurn      =  -1003,
    INSFMGBasketballEventEmpty          =  -1004,
};


typedef NS_ENUM(NSInteger, INSFMGBasketballSences) {
    INSFMGBasketballSencesHalfCourt      =  1,
    INSFMGBasketballSencesFullCourt      =  2,
};



@interface INSFMGBasketballResult : NSObject

@property (nonatomic) INSFMGBasketballEvent event;

@property (nonatomic) INSFMGBasketballTrackerOlineResultState state;

@property (nonatomic) double resizetimecost;

@property (nonatomic) double bvatimecostBasketball;

@property (nonatomic) double bvatimecostPerson;

@property (nonatomic) CGRect basket;

@property (nonatomic) CGRect basketball;

@property (nonatomic) bool balllost;

- (instancetype) initResultDefault;

@end



/// init configuration
@interface INSFMGBasketballConfiguration : NSObject

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    // 保存模型ID和路径的数组

@property (nonatomic, copy) NSString * modelpath;                /// 模型路径

@property (nonatomic, copy) NSString * cachepath;                /// 缓存路径

@property (nonatomic) CGFloat edgetghreshold;              /// 云台边缘阈值

@property (nonatomic) int width;                           /// 缩放后的宽值

@property (nonatomic) int height;                          /// 缩放后的高值

@property (nonatomic) bool fmgdebug;                       /// 是否开放打印(包含图片写入) 

@property (nonatomic) bool fmgbvacosttime;                 /// 是否统计bva算法耗时

@property (nonatomic) bool roienable;                      /// _enable_roi_detect temp test for app

@property (nonatomic) INSFMGBasketballSences scenes;        /// Half\Full

@end


NS_ASSUME_NONNULL_END
