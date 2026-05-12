//
//  INSDeepTrackerResult.h
//  INSCoreMedia
//
//  Created by ruiwen feng on 2023/7/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN


///#逐帧返回的数据 追踪正在持续
@class INSScreenRecorder;
typedef NS_ENUM(NSInteger, INSDeepTrackerResultState) {
    INSDeepTrackerResultStateUnDo           =  -1,      /// 初始状态(外部不会获取到)
    INSDeepTrackerResultStateInit           =   1,      /// 追踪初始化(外部不会获取到)
    INSDeepTrackerResultStateTracking       =   2,      /// 正在追踪
    INSDeepTrackerResultStateRecovering     =   3,      /// 追踪目标丢失，但是在找回
    INSDeepTrackerResultStateFinish         =   4,      /// 追踪目标完全丢失，找回失败
    INSDeepTrackerResultStateFailed         =   5,      /// 追踪算法底层错误，直接退出
    INSDeepTrackerResultStateStop           =   6,      /// 用户手动停止追踪(外部不会获取到)
    INSDeepTrackerResultStateReachEnd       =   7,      /// 到达结束时间(外部不会获取到)
};
///#返回本次追踪的数据 表示一次追踪停止
typedef NS_ENUM(int, INSDeepTrackerResultFinishState) {
    INSDeepTrackersResultFinishStateManually            =   1,  /// 追踪手动停止(外部发送stop)
    INSDeepTrackersResultFinishStateReachEnd            =   2,  /// 到达结束时间停止
    INSDeepTrackersResultFinishStateInterrupt           =   3,  /// 追踪自然停止 (目标丢失)
    INSDeepTrackersResultFinishStateFailed              =   4,  /// 追踪失败停止
    INSDeepTrackersResultFinishStateEnterTransitions    =   5,  /// 追踪停止进入转场
};

@interface INSDeepTrackerResult : NSObject
@property (nonatomic, assign) INSDeepTrackerResultState state;
@property (nonatomic, assign) CGRect box;
@property (nonatomic, assign) float fov;
@end



@interface INSDeepTrackerResults : NSObject
@property (nonatomic, assign) INSDeepTrackerResultFinishState state;
@property (nonatomic, strong) INSScreenRecorder * recorder;
@end

NS_ASSUME_NONNULL_END
