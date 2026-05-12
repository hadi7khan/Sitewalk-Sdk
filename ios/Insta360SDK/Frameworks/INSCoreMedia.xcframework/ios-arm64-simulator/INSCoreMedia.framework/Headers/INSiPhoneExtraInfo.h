//
//  INSiPhoneExtraInfo.h
//  INSCoreMedia
//
//  Created by HFY on 2020/11/27.
//  Copyright © 2020 insta360. All rights reserved.
//

#import "INSiPhoneMetaData.h"
#import "INSiPhoneGyroData.h"
#import "INSiPhoneExposureData.h"
#import "INSiPhoneMapTimeData.h"
#import "INSiPhoneFrameInfoData.h"
#import "INSiPhoneTrackInfoData.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneExtraInfo : NSObject

@property(nonatomic, strong, nullable)INSiPhoneMetaData *metaData;
@property(nonatomic, strong, nullable)INSiPhoneGyroData *gyroData;
@property(nonatomic, strong, nullable)INSiPhoneMapTimeData *maptimeData;
@property(nonatomic, strong, nullable)INSiPhoneFrameInfoData *frameInfoData;
@property(nonatomic, strong, nullable)INSiPhoneTrackInfoData *trackInfoData;

-(instancetype)init;

@end

NS_ASSUME_NONNULL_END
