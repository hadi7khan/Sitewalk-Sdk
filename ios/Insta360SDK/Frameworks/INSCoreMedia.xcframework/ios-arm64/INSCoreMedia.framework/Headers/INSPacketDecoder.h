//
//  InsPacketDecoder.h
//  INSCoreMedia
//
//  Created by 胡康 on 2024/3/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef InsPacketDecoder_h
#define InsPacketDecoder_h

#import <UIKit/UIKit.h>

@interface INSEncodedData : NSObject <NSSecureCoding>

@property (nonatomic) NSData* packetInfo;
@property (nonatomic) NSData* data;
@property (nonatomic) NSData* sideData;
@property (nonatomic) int sideType;

@end

@interface INSPacketDecoderSettings : NSObject

@property (nonatomic) int32_t codecId;
@property (nonatomic) int32_t width;
@property (nonatomic) int32_t height;
@property (nonatomic) double fps;
@property (nonatomic) NSData* _Nonnull extradata;

@end

@interface INSOutImage : NSObject

@property (nonatomic) UIImage* _Nonnull retImage;
@property (nonatomic) float pts;

@end

@interface INSPacketDecoder : NSObject

- (NSError* _Nullable)setup:(INSPacketDecoderSettings* _Nonnull)settings;

- (NSError* _Nullable)decode:(NSMutableArray<INSEncodedData*>*)packetDatas;

- (NSError* _Nullable)sendEof;

- (INSOutImage* _Nullable)getOutImage;

@end

#endif /* InsPacketDecoder_h */
