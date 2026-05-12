//
//  INSiPhoneExtraInfoRead.h
//  INSCoreMedia
//
//  Created by HFY on 2020/11/26.
//  Copyright © 2020 insta360. All rights reserved.
//

#import "INSiPhoneExtraInfo.h"

NS_ASSUME_NONNULL_BEGIN

/// @brief 读取哪些数据，为 true 表示读取该数据，为 false 表示不读取该数据，默认全部为false
@interface INSOpenMode : NSObject
@property bool open_meta;
@property bool open_gyro;
@property bool open_maptime;
@property bool open_frameInfo;
@property bool open_trackInfo;

-(instancetype)init;
-(void)allData;

@end

//typedef struct OpenMode OpenMode;

@interface INSiPhoneExtraInfoRead : NSObject

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithPath:(NSString*)path;
//-(instancetype)initWithGyroFile:(NSString*)gyroFile exposureFile:(NSString*)exposureFile;

/// 解析extrainfo，成功返回nil， 失败error
-(NSError*_Nullable)open:(INSOpenMode*)openMode;

@property(nonatomic, strong, nullable)INSiPhoneExtraInfo *extraInfo;

@end

NS_ASSUME_NONNULL_END
