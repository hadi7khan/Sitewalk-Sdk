//
//  INSIdleAnalyzeAsset.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2025/3/8.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// A3(X5) 机内会进行闲时分析, App端会将数据进行加载到本地。
///
/// 文件命名
///     VID_20250303_102919_00_048.mp4.analyze
///     VID_20181020_074622_00_001.insv.analyze
///
/// 循环录影文件
///     以第一个视频文件来进行命名
///     VID_20250319_194402_00_001.insv.analyze
///

///
/// 作用：机内开启闲时分析，会生成一个文件尾相同布局的单独文件，布局如下（不包含gyro和exposure）
///
/// -------    editor                   -------
/// -------    forwarddirection         -------
/// -------    apei                     -------
/// -------    metadata                 -------
/// -------    ALL(包含各个段的offset和size) -----
///
///
/// 全景素材包含： editor/forwarddirection/apei/metadata
/// 广角素材包含： editor/metadata

/// metadata中， 只包含autoClipParam

@interface INSIdleAnalyzeMetaData : NSObject

//// parse出来的auto clip param
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionPlatform;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionAlgorithm;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionModelVerMajor;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionModelVerMinor;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionModelVerPatch;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionSvcVerMajor;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionSvcVerMinor;
@property (nonatomic, assign, readonly) NSInteger autoClipParamAutoClipVersionSvcVerPatch;
@property (nonatomic, assign, readonly) double autoClipParamSampleRate;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamImgW;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamImgH;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamImgPitch;
@property (nonatomic, assign, readonly) NSInteger autoClipParamDataStorage;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamFps;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamSeqDiff;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamPtsDiff;
@property (nonatomic, assign, readonly) NSUInteger autoClipParamTotalFrame;

@end

@interface INSIdleAnalyzeAsset : NSObject

@property (nonatomic, strong, readonly, nullable) NSData *editData;
@property (nonatomic, strong, readonly, nullable) NSData *forwardDirectionData;
@property (nonatomic, strong, readonly, nullable) NSData *apeiData;
@property (nonatomic, strong, readonly, nullable) INSIdleAnalyzeMetaData *metaData;
- (instancetype)init NS_UNAVAILABLE;

/// 对于普通素材，只有一个bin文件
/// 对于循环录影素材，固件会合并多个素材的分析结果，要一个bin文件，bin文件命名以第一个文件命名
- (instancetype)initWithPath:(NSString *)binPath;

/// 不耗时
/// parse 完之后可以访问
- (BOOL)parse;

/// 在parse完之后, 可以打印所有的frameInfo，便于调试
- (NSString *)dumpAllFrameInfo;

@end

NS_ASSUME_NONNULL_END
