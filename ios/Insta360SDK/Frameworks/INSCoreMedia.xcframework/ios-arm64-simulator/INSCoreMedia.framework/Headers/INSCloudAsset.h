//
//  INSCloudAsset.h
//  INSCoreMedia
//
//  Created by Yngwie Pang on 2023/11/30.
//  Copyright © 2023 insta360. All rights reserved.
//

#ifndef INSCloudAsset_h
#define INSCloudAsset_h
#import <Foundation/Foundation.h>
#import "INSAsset.h"
#import "INSExtraInfo.h"
#import "INSDemuxerInfo.h"

NS_ASSUME_NONNULL_BEGIN
typedef NS_ENUM(NSInteger,CloudAssetErrorCode){
    CloudAssetSuccess = 0,
    CloudAssetParserError = -1001,
    CloudAssetGetInfoInfoError = - 1002,
    CloudAssetPathNil = -1003,
};
#pragma mark - INSCloudAsset
@interface INSCloudAsset : INSAsset

@property (nonatomic, nullable, readonly) INSDemuxerInfo *demuxerInfo;

- (instancetype)initWithVideoUrl:(NSString *)videoUrl jsonString:(NSString * _Nullable)jsonString;
- (instancetype)initWithVideoUrl:(NSString *)videoUrl jsonString:(NSString * _Nullable)jsonString cacheDir:(NSString * _Nullable)cacheDir netId:(int64_t) netId;
- (nullable NSError *)Parse:(INSAssetParserOption)option;

-(double)Bitrate;
-(bool)HasVideo;
-(bool)HasAudio;
-(NSInteger)VideoWidth;
-(NSInteger)VideoHeight;
-(double)VideoFramerate;
-(double)FirstFrameTimeOffsetMs;
-(double)VideoRealBaseFramerate;
-(double)VideoDurationS;
-(double)VideoBitrate;
-(NSString*)VideoCodecName;
-(double)VideoRotate;
-(double)AudioDurationS;
-(NSInteger)AudioChannelCount;
-(double)AudioChannelLayout;
-(NSInteger)AudioSampleRate;
-(double)AudioBitrate;
-(NSString*)AudioCodecName;
-(bool)HasSphereMapping;
-(bool)HasStereo3d;
-(bool)GetSphereMappingTypeName:(NSString*)sphereProjection;
-(bool)GetStereo3dTypeName:(NSString*)stereo3DType;
-(bool)HasSpatialAudio;

@end
NS_ASSUME_NONNULL_END
#endif /* INSCloudAsset_h */
