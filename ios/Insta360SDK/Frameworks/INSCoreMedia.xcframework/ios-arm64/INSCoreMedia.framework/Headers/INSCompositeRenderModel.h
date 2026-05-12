//
//  INSCompositeRenderModel.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/11/18.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSRenderModel.h"

NS_ASSUME_NONNULL_BEGIN
@class INSCompositeSetup;
@interface INSCompositeRenderModel : INSRenderModel

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithRenderModelType:(INSRenderModelType*)type NS_UNAVAILABLE;

- (instancetype)initWithSubModelPrevModel:(INSRenderModel*)prevModel nextModel:(INSRenderModel*)nextModel;

// TODO: use INSCompositeSetup
//- (instancetype)

- (BOOL) setProgress:(double)progress;

- (void)setDualCamera:(bool)isDualCamera;
- (void)setUseRadius:(bool)useRadius;

- (void)setPreModelLayout:(float)x y:(float)y width:(float)width height:(float)height;

- (void)setNextModelLayout:(float)x y:(float)y width:(float)width height:(float)height;

- (INSRenderModel*)getPreRenderModel;
- (INSRenderModel*)getNextRenderModel;

- (void)setSkipRenderSubView;
- (void)setSubRenderViewRadius:(float)cornerRadius;

@end

NS_ASSUME_NONNULL_END
