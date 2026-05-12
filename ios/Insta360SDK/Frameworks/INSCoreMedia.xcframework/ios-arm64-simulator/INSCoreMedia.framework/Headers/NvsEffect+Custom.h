//
//  NvsEffect+Custom.h
//  INSCoreMedia
//
//  Created by Mac on 2021/6/2.
//  Copyright © 2021 insta360. All rights reserved.
//
#if !TO_B_SDK
#import <NvEffectSdkCore/NvsEffectRenderCore.h>
#import <NvEffectSdkCore/NvsEffectSdkContext.h>
#import <NvEffectSdkCore/NvsEffect.h>
#else

#import <Foundation/Foundation.h>
#import "INSNvFilter.h"

#endif

NS_ASSUME_NONNULL_BEGIN

@interface NvsEffect (Custom)

/// 跳过渲染，优先级高于[inPoint, outPoint]
@property (nonatomic) bool skipRender;
/// （兼容旧属性，后续移除）是则使用clip相关属性辅助判断，否则单纯按时间戳判断
@property (nonatomic) bool clipExclusive;
/// 效果起始时间所属clip序号，仅当clipExclusive为true时生效
@property (nonatomic) int clipIndexStart;
/// 效果结束时间所属clip序号，仅当clipExclusive为true时生效
@property (nonatomic) int clipIndexEnd;
/// （兼容旧属性，后续移除）所属clip的序号，仅当clipExclusive为true时生效，【会同时覆盖clipIndexStart和clipIndexEnd】
@property (nonatomic) int clipIndex;
/// 起始时间是否与clipIndexStart的起始时间重合，仅当clipExclusive为true时生效
@property (nonatomic) bool startsWithClip;
/// 结束时间是否与clipIndexEnd的结束时间重合，仅当clipExclusive为true时生效
@property (nonatomic) bool endsWithClip;
/// 强制起止时间区间不包含左端点（inPoint），默认false
@property (nonatomic) bool forceRangeLeftOpen;
/// 强制起止时间区间不包含右端点（outPoint），默认false
@property (nonatomic) bool forceRangeRightOpen;

- (NSString *)fetchPackageId;

@end

NS_ASSUME_NONNULL_END
