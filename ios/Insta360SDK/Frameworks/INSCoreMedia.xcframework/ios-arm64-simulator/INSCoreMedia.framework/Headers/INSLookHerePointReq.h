//
//  INSLookHerePointReq.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/8/7.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <INSCoreMedia/INSLookHerePoint.h>
#import <GLKit/GLKVector3.h>

NS_ASSUME_NONNULL_BEGIN

/// @brief 请求lookHerePoint，会返回一个 `INSLookHerePoint` 数据
@interface INSLookHerePointReq : NSObject
@property (nonatomic, assign) CGPoint screenPoint;
@end

/// @brief 请求更新当前点的屏幕坐标，会返回屏幕坐标
@interface INSScreenPointReq : NSObject
/// 将当前的打点的`INSPointModel`数据的 `spherePoint` 传递过来
@property (nonatomic, assign) GLKVector3 spherePoint;
@end

/// @brief 恢复到之前打点的camera状态
@interface INSRecoverLookHerePointStateReq : NSObject
@property (nonatomic, strong) INSLookHerePoint *pointData;
@end

/// @brief 请求将screenPoint移动到中心
@interface INSMoveToCenterReq : NSObject
@property (nonatomic, assign) CGPoint screenPoint;
@end
NS_ASSUME_NONNULL_END
