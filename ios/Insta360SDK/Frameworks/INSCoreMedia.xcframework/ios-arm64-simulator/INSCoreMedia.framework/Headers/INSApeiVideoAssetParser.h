//
//  INSApeiVideoAssetParser.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2024/12/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSApeiVideoParams.h"
#import "INSApeiModelResult.h"
#import "INSApeiOneShotInput.h"

#import "INSAsset.h"
#import "INSRuntimeStabilizer.h"


NS_ASSUME_NONNULL_BEGIN

@interface INSApeiVideoAssetParser : NSObject

- (NSError * _Nullable)parseApeiWithAsset:(INSAsset *)videoAsset
                 runtimeStabilizer:(INSRuntimeStabilizer *)runtimeStabilizer
                            triggerSource:(NSString *)triggerSource
                      progressBlock:(void (^)(float progress))progressBlock;

- (NSError *)parseApeiDataWithByteArray:(NSData *)data
                      runtimeStabilizer:(INSRuntimeStabilizer *)runtimeStabilizer
                                   fps:(float)fps
                       totalFrameCount:(int)totalFrameCount
                          progressBlock:(void (^)(float progress))progressBlock;

- (BOOL)checkApeiFrontInCameraValid:(INSAsset *)videoAsset;

- (NSError * _Nullable) saveResult: (NSString *)frontEndDataPath isDebug:(BOOL)isDebug;

- (double) getPerformance;

@end

NS_ASSUME_NONNULL_END
