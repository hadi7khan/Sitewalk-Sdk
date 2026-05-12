//
//  INSSceneClassify.h
//  INSCoreMedia
//
//  Created by insta360 on 2022/11/16.
//  Copyright © 2022 insta360. All rights reserved.
//

///
/// 场景分类器算法OC层代码
/// 1、输入pixelbuffer 以及图片旋转信息 大小等等信息、输出场景类型NSString的字符串
/// 2、和FMG一样，需要进行图片的resize + transform
/// 3、送帧的间隔为500ms 一旦获取到结果之后需要冷却3min 这个逻辑不在平台组
///

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSFMGSceneClassifyConfiguration.h"


NS_ASSUME_NONNULL_BEGIN
@class INSFMGSceneClassifyConfiguration;


@interface INSFMGSceneClassifyOnline: NSObject

@property (nonatomic, readonly) INSFMGSceneClassifyConfiguration * configuration;

- (instancetype) init NS_UNAVAILABLE;


/// 下面的接口是暴露给app层的接口
- (nullable instancetype)initWithConfiguration:(INSFMGSceneClassifyConfiguration*) configuration;

- (INSFMGSceneClassifyResult*) FMGClassify:(CVPixelBufferRef)pixelBuffer;

- (NSString* __nullable) FMGGetFrameScene;

- (float) FMGGetFrameSceneConfidence;

- (void)close;


/// DEBUG BY URL
-(nullable instancetype) initWithTestURL:(NSURL*) URL Cache:(NSString *)cacheImageDir;

-(void)FMGClassifyURL;

@end
NS_ASSUME_NONNULL_END
