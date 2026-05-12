//
//  INSVirtualGimbalDataSource.h
//  INSCoreMedia
//
//  Created by pengwx on 2017/5/16.
//  Copyright © 2017年 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>
#import "INSExtraGyroData.h"

CF_EXTERN_C_BEGIN

struct ins_virtual_gimbal_info {
    int64_t timestamp;      //millisecond
    double fov;
    double distance;
    double quat_x;
    double quat_y;
    double quat_z;
    double quat_w;
    double rect_x;
    double rect_y;
    double rect_w;
    double rect_h;
    uint32_t track_result;
};

typedef struct ins_virtual_gimbal_info ins_virtual_gimbal_info;

CF_EXTERN_C_END

NS_ASSUME_NONNULL_BEGIN

// 数据接收协议
@protocol INSVirtualGimbalReceiverProtocol <NSObject>

- (void)onVirtualGimbalDataUpdate:(ins_virtual_gimbal_info *)info;

@end

typedef NS_ENUM(NSUInteger, INSVirtualGimbalDataSourceType) {
    INSVirtualGimbalDataSourceTypeUnknown,
    // A3
    INSVirtualGimbalDataSourceTypeA3,
};

// 数据源
@interface INSVirtualGimbalDataSource : NSObject<NSCopying, NSMutableCopying>

@property (nonatomic, readonly) INSVirtualGimbalDataSourceType sourceType;

- (void) openWithHandler:(void(^)(ins_virtual_gimbal_info *info, NSError *error))handler;
- (void) close;
- (void) startVirtualGimbalData:(id<INSVirtualGimbalReceiverProtocol>)receiver;
- (void) stopVirtualGimbalData:(id<INSVirtualGimbalReceiverProtocol>)receiver;

@end

NS_ASSUME_NONNULL_END
