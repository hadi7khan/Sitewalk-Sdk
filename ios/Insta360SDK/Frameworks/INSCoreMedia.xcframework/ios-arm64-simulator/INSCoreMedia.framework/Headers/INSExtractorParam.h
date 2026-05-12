//
//  INSExtractorConfig.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/2/10.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSExtractorConfig_h
#define INSExtractorConfig_h

#import "INSVideoAsset.h"

@interface INSExtractorConfig : NSObject
@property (nonatomic, assign) BOOL is2x1Pano;
@property (nonatomic, assign) BOOL copyVideoHwaccel;
@property (nonatomic, nullable, strong) NSArray<NSNumber *> *frameIndexVec; // 使用 NSNumber 代替 std::vector<int>
@property (nonatomic, assign) double interval;
@end

@interface INSExtractorParam : NSObject
// 全景视频路径
@property (nonatomic, nonnull, strong) NSArray<NSString *> *urls;

// 全景视频对应的VideoAsset
@property (nonatomic, nonnull, strong) INSVideoAsset *asset;

@property (nonatomic, nonnull, strong) INSExtractorConfig *config;

@end
@class INSPlayerImage;
@interface IndexedFrameImage :NSObject
@property (nonatomic, nonnull, strong) INSPlayerImage *image;
@property (nonatomic, assign) int index;
@end

#endif /* INSExtractorConfig_h */
