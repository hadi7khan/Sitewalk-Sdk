//
//  INSAnalyzeConfigApeiBackEnd.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2025/1/14.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <INSCoreMedia/INSAnalyzeConfigBase.h>

#import "INSVideoAsset.h"


#import "INSDebugConfig.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_OPTIONS(NSInteger, ViewAspect) {
    R_16x9 = 1 << 0,     // 1
    R_4x3 = 1 << 1,      // 2
    R_235x100 = 1 << 2,  // 4
    R_9x16 = 1 << 3,     // 8
    R_1x1 = 1 << 4       // 16
};

@interface INSApeiBackEndConfig : NSObject
// 全景视频对应的VideoAsset
@property (nonatomic, nonnull, strong) INSAsset *asset;

@property (nonatomic, assign) int viewAspectType;

@property (nonatomic, nonnull, copy) NSString *frontEndPbDataPath;

@property (nonatomic, nonnull, copy) NSString *backEndPbDataPath;

// 调试开关：是否在debugPath目录下写入中间产物
@property (nonatomic, assign) bool isDebug;
@property (nonatomic, assign) bool isRidingScene;

@end




@interface INSAnalyzeConfigApeiBackEnd : INSAnalyzeConfigBase

- (instancetype)init;

- (void)setConfig:(INSApeiBackEndConfig *)config;

@end

NS_ASSUME_NONNULL_END
