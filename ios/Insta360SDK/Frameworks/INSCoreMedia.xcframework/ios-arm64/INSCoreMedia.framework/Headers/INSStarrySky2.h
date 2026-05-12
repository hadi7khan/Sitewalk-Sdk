//
//  INSStarrySky2.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2023/6/1.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <UIKit/UIkit.h>


NS_ASSUME_NONNULL_BEGIN
typedef NS_ENUM(NSInteger, INSStarryMode) {
   INSStarryModeVideo = 0,
   INSStarryModeImage = 1,
};
typedef void (^ErrorHandler)(NSError *error);
@interface INSStarrySky2 : NSObject

// 捕获异常返回的Error 的初始化方式
//- (nullable instancetype)initWithError:(NSError **)error;

// block返回异常error
- (nullable instancetype)initWithErrorHandler:(ErrorHandler)errorHandler;

/// 缩放的尺寸，由调用者在open的时候传入，sdk内部不再根据尺寸自行计算
/// 对于video类型，外部会自行缩放，然后根据缩放后的尺寸传入尺寸
/// 对于image类型，外部不会缩放，但是外部需要告知目标尺寸，有sdk内部进行缩放
/// 对于8k 12k素材，你需要传入一个缩放后的目标尺寸
-(void)open:(BOOL)panoType width:(NSInteger)width height:(NSInteger)height;

-(void)loadConfiguration:(INSStarryMode)starryMode exposuretime:(NSNumber*)exposuretime tailLength:(NSNumber*)tailLength;
// 星轨视频接口
-(nullable UIImage*)starrySkyWithData:(NSData *)data;
// 星轨图片接口
-(nullable UIImage*)starrySkyWithURLS:(NSArray<NSURL*>*)urls;

//-(CVPixelBufferRef)starrySkyPixelBufferWithData:(NSData*)data;

@end

NS_ASSUME_NONNULL_END
