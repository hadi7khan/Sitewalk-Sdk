//
//  INSMetalStickerMapFilter.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/12/15.
//  Copyright © 2022 insta360. All rights reserved.
//

#import "INSMetalFilter.h"

NS_ASSUME_NONNULL_BEGIN


struct StickerFilterRatio {
    float opacityRatio;
    float RadRatio;
};

typedef struct StickerFilterRatio StickerFilterRatio;

@interface INSMetalStickerMapFilter : INSMetalFilter

///
/// - Parameters:
///   - stickerPath: 贴图路径
///   - sizeScale: 归一化
- (instancetype)initWithStickerImage:(UIImage *)stickerImage StickerFilterRatio:(StickerFilterRatio)ratio;

//- (void)setSourceWidth:(int)sourceWidth sourceHeight:(int)sourceHeight;
//- (void)setStickerPath:(NSString *)stickerPath;
//- (void)setSizeScale:(CGSize)scaleSize;

@end

NS_ASSUME_NONNULL_END
