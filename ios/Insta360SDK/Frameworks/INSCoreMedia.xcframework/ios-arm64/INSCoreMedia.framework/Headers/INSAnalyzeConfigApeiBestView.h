//
//  INSAnalyzeConfigApeiBestView.h
//  INSCoreMedia
//
//  Created by DeciusGoldenBlade on 2024/10/21.
//  Copyright © 2024 insta360. All rights reserved.
//

#import "INSAnalyzeConfigBase.h"

#import <INSCoreMedia/INSBestViewAlgorithmWrapper.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSAnalyzeConfigApeiBestView : INSAnalyzeConfigBase

- (instancetype)init;

- (void)setConfig:(INSBestViewConfig *)config;

@end

NS_ASSUME_NONNULL_END
