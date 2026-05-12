//
//  Header.h
//  INSCoreMedia
//
//  Created by zhou on 2023/11/8.
//  Copyright © 2023 insta360. All rights reserved.
//

#ifndef CPL_DESERIALIZER_H
#define CPL_DESERIALIZER_H

#import <INSCoreMedia/INSCoreMedia.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSCubePlaylist : NSObject

-(int)getMajorVersion;
-(int)getMinorVersion;
-(int)getSliceCount;
-(NSString *)getSliceUrl : (int) index;
-(NSString *)getDefaultBackgroundUrl;
-(NSString *)getAudioUrl;
-(int)getPanoWidth;
-(int)getCubeWidthExtend;
-(bool)getIsEnableEac;
-(double)getDurationMs;
-(bool)getHasAudio;
-(int)getWidth;
-(int)getHeight;
-(double)getFramerate;

+(bool) isCubePlaylistUrl : (NSString *) urlStr;
+(int) getCplMajorVersion;
+(int) getCplMinorVersion;

@end


@interface INSCplDeserializer : NSObject

-(instancetype)initWithURL: (NSURL*)url;
-(INSCubePlaylist*)getPlaylist;
-(void)interrupt;
-(int)deserialize;      // 0 : ok, other else

@end

NS_ASSUME_NONNULL_END

#endif
