//
//  INSCutsceneClipRes.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/6/25.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSPreviewCutsceneClipRes : NSObject

@property (nonatomic) int cutsceneClipIndex;

@property (nonatomic) int clipIndex;

@end

@interface INSExportCutsceneClipRes : NSObject

@property (nonatomic) int cutsceneClipIndex;

@property (nonatomic) int clipIndex;

@property (nonatomic) double cutsceneStartMediaTimeMs;

@property (nonatomic) double cutsceneEndMediaTimeMs;

@end

NS_ASSUME_NONNULL_END
