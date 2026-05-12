//
//  INSApeiVideoParams.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2024/12/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSApeiVideoParams_h
#define INSApeiVideoParams_h


#endif /* INSApeiVideoParams_h */

#import <Foundation/Foundation.h>

@interface INSApeiVideoParams : NSObject

@property (nonatomic, copy) NSString *videoName;  // 视频名称
@property (nonatomic, assign) NSInteger videoFrameNum;  // 帧数
@property (nonatomic, assign) NSInteger videoWidth;  // 视频宽度
@property (nonatomic, assign) NSInteger videoHeight;  // 视频高度
@property (nonatomic, assign) double videoDuration;  // 视频时长
@property (nonatomic, assign) double videoFps;  // 帧率

- (instancetype)initWithName:(NSString *)videoName
                  frameNum:(NSInteger)videoFrameNum
                   width:(NSInteger)videoWidth
                  height:(NSInteger)videoHeight
                duration:(double)videoDuration
                      fps:(double)videoFps;

@end
