//
//  INSCubemapFrameExtracter.h
//  INSCoreMedia
//
//  Created by zhou on 2023/11/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#ifndef INSCubemapFrameExtracter_h
#define INSCubemapFrameExtracter_h

#import <INSCoreMedia/INSCoreMedia.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSCubemapConfig : NSObject

@property (nonatomic) int panoWidth;

@property (nonatomic) int cubeWidthExtend;

@property (nonatomic) int projectionType;

@property (nonatomic) int width;

@end

NS_ASSUME_NONNULL_END

#endif /* INSCubeThumbExporter_h */
