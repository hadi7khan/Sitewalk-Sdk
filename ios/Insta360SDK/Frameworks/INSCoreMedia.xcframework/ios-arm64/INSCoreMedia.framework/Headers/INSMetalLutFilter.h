//
//  INSMetalLutFilter.h
//  INSCoreMedia
//
//  Created by 那强 on 2022/9/14.
//  Copyright © 2022 insta360. All rights reserved.
//

#import "INSMetalFilter.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSMetalLutFilter : INSMetalFilter

@property (nonatomic, readonly) float intensity;

- (instancetype)init NS_UNAVAILABLE;

- (instancetype)initWithLutData:(NSData *)lutData intensity:(float)intensity;

/// 支持同一个对象更新lut数据
- (BOOL)setLutData:(NSData *)lutData;

- (void)setIntensity:(float)intensity;

@end

NS_ASSUME_NONNULL_END
