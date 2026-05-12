//
//  InsBasketBallCameraMovementGenerator.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/3/14.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN

@interface CameraMovementParamter : NSObject
@property (nonatomic, assign) double x;
@property (nonatomic, assign) double y;
@property (nonatomic, assign) double near;
@property (nonatomic, assign) double zoom;
- (instancetype)initWithX:(double)x Y:(double)y Near:(double)near Zoom:(double)zoom;
@end

@interface InsGeneratorConfig : NSObject

@property (nonatomic, copy) NSString *ballModelPath;

- (instancetype)initWithModelPath:(NSString *)ballModelPath;

@end

@interface InsBasketBallCameraMovementGenerator : NSObject

- (instancetype)init;
/// -1 表示失败，0表示成功
- (int)prepare:(InsGeneratorConfig *)config;
/// @param url 文件url
/// @param mediaFileSize 去除文件尾的文件大小，单位：字节,,如果传入0，表示无文件尾
/// -1 表示失败，0表示成功
- (int)feedFrameFromURL:(NSURL*)url mediaFileSize:(int64_t)mediaFileSize;
- (int)feedFrameFromURLs:(NSArray<NSURL*>*)urls mediaFileSize:(int64_t)mediaFileSize;
/// -1 表示失败，0表示成功
- (int)process;
/// -1 表示失败，0表示成功
- (CameraMovementParamter *)getCameraMoveentParamterWithSrcTimeMs:(double)srcTimeMs;

@end

NS_ASSUME_NONNULL_END
