//
//  Header.h
//  INSCoreMedia
//
//  Created by dml on 2023/12/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSExtraEditorData.h"
#import "INSForwardData.h"
#import "INSVideoAsset.h"

//#import "AutoPanoCutRenderFilm.h"


@class INSAutoPanoCutBackendInfo;
@class INSAutoPanoCutFilmmakerInfo;
@class INSAutoEditorPanoResult;

typedef NS_ENUM(NSInteger, INSAutoPanoCutOrderType) {
    INSAutoPanoCutOrderTypeTime= 0,
    INSAutoPanoCutOrderTypeScore = 1,
    INSAutoPanoCutOrderTypeTimeScore = 2,
    INSAutoPanoCutOrderTypeRandom = 3,
    INSAutoPanoCutOrderTypeUnorder = 4,
};

#pragma mark - INSAutoPanoCutBackend
@interface INSAutoPanoCutBackend : NSObject

-(NSError *)loadInfo:(INSAutoPanoCutBackendInfo*)info;

-(void)getResult;

/**
 * 解析出前进方向Data
 */

+(INSForwardData*)getForwardDataAsset:(INSVideoAsset*)asset;

/**
 * 从文件尾剪辑数据中获取全景自动剪辑数据，并结构化
 */
+(NSError*)getFilmmakerInfoByExtraData:(INSExtraEditorData*)editorData filmmakerInfo:(INSAutoPanoCutFilmmakerInfo**)filmmakerInfo;

+(double)getCurrentTimeMsFrameId:(int)frameId fps:(double)fps;


+(void)setDebugModel:(BOOL)isDebug path:(NSString*)path;


@end





#pragma mark - INSAutoPanoCutBackendInfo
@interface INSAutoPanoCutBackendInfo : NSObject

@property(nonatomic)int width;
@property(nonatomic)int height;
@property(nonatomic)double fft;
@property(nonatomic)INSAutoPanoCutOrderType type;


/*
 * debug
 */
@property(nonatomic)BOOL isDebug;
@property(nonatomic, copy)NSString* debugPath;


@property(nonatomic, strong)NSArray<INSAutoPanoCutFilmmakerInfo*>* filmmarkerInfos;

@end

#pragma mark - INSAutoPanoCutFilmmakerInfo （机内/机外）的分析结果

@interface INSAutoPanoCutFilmmakerInfo : NSObject
 
@property(nonatomic, copy)NSString *timeInfo;

@property(nonatomic)int frameCount;

@property(nonatomic)float fps;

@property(nonatomic, copy)NSString *name;

// 文件尾获取
@property(nonatomic)int width;
@property(nonatomic)int height;

@end
