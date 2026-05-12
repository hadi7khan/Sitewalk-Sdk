//
//  INSSnapshotInfoReq.h
//  INSCoreMedia
//
//  Created by Insta360 on 2023/8/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN



/// snapinfo的信息
@interface INSSnapshotInfoReq: NSObject

@property (nonatomic) int snapshotWidth;

@property (nonatomic) int snapshotHeight;

@end

NS_ASSUME_NONNULL_END
