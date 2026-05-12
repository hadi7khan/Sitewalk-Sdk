//
//  INSVirtualGimbalRecorder.h
//  INSCoreMedia
//
//  Created by HFY on 2020/5/18.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#include "INSScreenRecorder.h"
#import "INSVirtualGimbalDataSource.h"
#import "INSGyroRealtimePlayer.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSVirtualGimbalRecorder : INSScreenRecorder<INSVirtualGimbalReceiverProtocol>

- (instancetype)initWithinitWithDataSource:(INSVirtualGimbalDataSource*)dataSource rectReceiver:(id<INSVirtualGimbalReceiverProtocol>)rectReceiver;
- (void)onVirtualGimbalDataUpdate:(ins_virtual_gimbal_info *)info;
+ (void)setGyroPlayer:(INSGyroRealtimePlayer *)gyro;
- (void)clearCache;

@end

NS_ASSUME_NONNULL_END
