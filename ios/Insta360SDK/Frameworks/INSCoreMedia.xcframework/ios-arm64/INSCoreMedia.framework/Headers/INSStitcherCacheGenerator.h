//
//  INSStitcherCacheGenerator.h
//  INSCoreMedia
//
//  Created by insta360 on 2025/5/22.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSPlayerProtocol.h"

NS_ASSUME_NONNULL_BEGIN
@class INSRenderModelType;

typedef NS_ENUM(NSInteger, INSBlenderType) {
    INSBgrCpu = 0,
    INSBgrCuda,
    INSBgrOpencl,
    INSBgrOpencl2,
    INSNV12Cpu,
    INSNV12Cuda,
    INSNV12CudaArray,
    INSNV12Opencl,
    INSNV12Opencl2,
    INSYuv420P_CPU,
    INSYuv420PCuda,
    INSYuv420POpencl,
    INSYuv420POpencl2,
    INSRawCpu,
    INSRawCuda,
    INSRawOpencl,
    INSRawOpencl2,
    INSOpencl2Svm,
    INSVulkan,
    INSMetal,
    INSNV12CudaHpc
};


/// 一个素材对应一个cache 只需要加载一次即可 主码流和副码流不可共用一个cache
@interface INSStitcherMapDataCache : NSObject

@property(nonatomic) NSString* videoName;

@property(nonatomic) int frameWidth;

@property(nonatomic) int frameHeight;

@property(nonatomic) BOOL isLrv;

@end


@interface INSStitcherCacheInfo : NSObject

-(instancetype)initWithMapDataCaches:(INSStitcherMapDataCache*)mainStitchCache secondaryStitchCache:(INSStitcherMapDataCache* _Nullable)secondaryStitchCache;

@end

@interface INSStitcherCacheGenerator: NSObject

/**
* @brief 生成拼接所需要的cache 减少初始化拼接器的耗时
* @param renderModeltype 每个素材对应的渲染配置
* @param videoName 素材名 .insv 结尾
* @param frameWidth 素材原始分辨率的宽度
* @param frameHeight 素材原始分辨率的高度
* @param isSepratedFisheye: 标识双鱼眼的素材形式，如果是单路双轨或双路文件单球，那么为true； 其他情况为 false
* @param blenderType IOS平台设置INSMetal
*/

+(INSStitcherMapDataCache*)generatorCacheWithRenderModelType:(INSRenderModelType*)renderModelType videoName:(NSString*)videoName frameWidth:(int)frameWidth frameHeight:(int)frameHeight isSepratedFisheye:(BOOL)isSepratedFisheye blenderType:(INSBlenderType)blenderType useForOptionalStream:(BOOL)useForOptionalStream;

@end

NS_ASSUME_NONNULL_END
