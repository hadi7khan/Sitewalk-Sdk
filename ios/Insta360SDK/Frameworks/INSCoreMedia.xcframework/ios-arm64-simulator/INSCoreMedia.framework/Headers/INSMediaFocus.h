//
//  INSMediaGyro.h
//  INSMediaApp
//
//  Created by pengwx on 16/8/10.
//  Copyright © 2016年 Insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSMotionData.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMediaFocus : NSObject

/**
 *  使用focus_media_data来初始化对象
 *  @param focus 焦点数据
 *  @return 实例对象，如果focus数据无效，则返回nil
 */
- (instancetype __nullable) initWithFocusData:(focus_media_data)focus;

- (instancetype) initWithXcoordinate:(double)x_coordinate Ycoordinate:(double)y_coordinate;


@property (nonatomic)double x_coordinate_;
@property (nonatomic)double y_coordinate_;

@end

NS_ASSUME_NONNULL_END
