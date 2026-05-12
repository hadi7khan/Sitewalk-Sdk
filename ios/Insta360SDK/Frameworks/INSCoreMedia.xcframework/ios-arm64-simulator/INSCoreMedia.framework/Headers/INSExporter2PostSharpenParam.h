//
//  INSExporter2PostSharpenParam.h
//  INSCoreMedia
//
//  Created by zhou on 2025/4/22.
//  Copyright © 2025 insta360. All rights reserved.
//

#import "INSExtraAAAData.h"
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSExporter2PostSharpenParam: NSObject
// sharpen_param.json
@property (nonatomic, copy) NSString* sharpenFile;
// Asset extraAAAData
@property (nonatomic) INSExtraAAAData* aaaData;
// Asset GetFirstFrameTimeOffsetMs()
@property (nonatomic) double firstFrameTimeOffsetMs;

@end

NS_ASSUME_NONNULL_END
