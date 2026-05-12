//
//  INSOffscreenRenderSession.h
//  INSCoreMedia
//
//  Created by 杜孟林 on 2024/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSVideoAsset.h"

NS_ASSUME_NONNULL_BEGIN
////ONEX4  保护镜（玻璃）
//INSOffsetConvertTypeOneX4_2_SphereProtectGlass,
////ONEX4  保护镜（塑胶）
//INSOffsetConvertTypeOneX4_2_SphereProtectPlasticCement,


typedef NS_ENUM(NSInteger, INSExportSimplifyError) {
    INSExportSimplifyErrorSuccess = 0,
    INSExportSimplifyErrorInitFailed = 3001,
    INSExportSimplifyErrorImageInitFailed = 4001,
};

@interface INSExportSimplifyParamManager : NSObject

-(instancetype)initWithAsset:(INSVideoAsset*) videoAsset;

- (nullable NSString*)getExportProjectInfo;

- (NSString*)fetchDenoiseParam;

@end


NS_ASSUME_NONNULL_END
