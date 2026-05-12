//
//  INSMetalOffscreenRenderSession.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSExporter2Session.h"
#import "INSRenderSession.h"

NS_ASSUME_NONNULL_BEGIN

@class INSExporter2Source;
@class INSExporter2Info;

/// 作为INSExporter2Session 的派生类，同时实现了INSRenderSession协议。
/// 既能够满足导出模块对原有导出流程基本能力的继承，也能够实现对request/result的配置能力。
@interface INSMetalExporter2Session : INSExporter2Session <INSRenderSession>

@property (nonatomic, readonly, weak) id<INSRenderSessionDelegate> delegate;

- (instancetype)init NS_UNAVAILABLE;

- (void)cancel;

- (void)shutdown;

/// 唯一构造方法
/// - Parameters:
///   - dataSource: 原文件的配置，索引视频素材，音频素材
///   - exporterInfo: 导出行为的配置，控制编码、解码的执行逻辑，输入视频的配置信息等
///   - delegate: request/result传输的桥梁
- (instancetype)initWithDataSources:(INSExporter2Source *)dataSource exporterInfo:(INSExporter2Info *)exporterInfo delegate:(id<INSRenderSessionDelegate>)delegate;

// 临时
- (void)setDebugOn:(BOOL)debugOn debugDir:(NSString * _Nullable)debugDir;

@end

NS_ASSUME_NONNULL_END
