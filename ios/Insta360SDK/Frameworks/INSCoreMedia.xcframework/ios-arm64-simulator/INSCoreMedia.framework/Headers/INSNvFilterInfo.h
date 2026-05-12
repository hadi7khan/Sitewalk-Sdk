//
//  INSNvFilterInfo.h
//  INSCoreMedia
//
//  Created by DeciusGoldenblade on 2023/6/26.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSFiltersInfo.h"

NS_ASSUME_NONNULL_BEGIN

@class NvsEffectSdkContext;
@class NvsEffect;
@class INSFiltersInfo;
@interface INSNvFilterInfo : INSFiltersInfoInterface
- (instancetype) init;
@property (nonatomic, nullable) NvsEffectSdkContext *context;       // 美摄授权后的上下文，仅.initResources时用到
@property (nonatomic, nullable) NSArray<NvsEffect *> *effects;      // 希望当前用于渲染的美摄效果list，当.initResources和.updateEffects时用到
+ (INSNvFilterInfo*) extractInstanceFromINSFiltersInfo:(INSFiltersInfo*)filtersInfo;
@end

typedef NS_ENUM(NSInteger, INSNvsEffectCoreError) {
    INSNvsEffectCoreErrorUnknown,
    INSNvsEffectCoreErrorInvalidTexture,
    INSNvsEffectCoreErrorInvalidPixelFormat,
    INSNvsEffectCoreErrorNotInitialized,
};


NS_ASSUME_NONNULL_END
