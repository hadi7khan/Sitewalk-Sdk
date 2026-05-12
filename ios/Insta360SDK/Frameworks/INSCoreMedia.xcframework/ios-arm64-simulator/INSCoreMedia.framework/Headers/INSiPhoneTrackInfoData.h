//
//  INSiPhoneTrackInfoData.h
//  INSCoreMedia
//
//  Created by Jormungand on 2022/11/16.
//  Copyright © 2022 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneTrackInfoData : NSObject

-(void)appendiPhonetimestamp:(double)timestamp track:(CGRect)track;

-(void)appendiPhonetimestamp:(double)timestamp track:(CGRect)track trackType:(int)trackType;

-(void)splitTrackInfoDataWithBall:(INSiPhoneTrackInfoData *_Nullable*_Nullable)ball
                           Basket:(INSiPhoneTrackInfoData *_Nullable*_Nullable)basket;

-(NSInteger)getTrackInfoDataCount;

@end

NS_ASSUME_NONNULL_END
