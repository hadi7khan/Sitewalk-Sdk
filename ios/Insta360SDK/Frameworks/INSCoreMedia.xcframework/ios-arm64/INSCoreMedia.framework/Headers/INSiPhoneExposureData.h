//
//  INSiPhoneExposureData.h
//  INSCoreMedia
//
//  Created by HFY on 2020/11/27.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

struct ins_iphone_exposure {
    double timestamp;
    double exposure;
};
typedef struct ins_iphone_exposure ins_iphone_exposure;

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneExposureData : NSObject

-(void)appendiPhoneTimestamp:(double)timestamp exposure:(double)exposure;

-(NSInteger)getExposureDataCount;
-(ins_iphone_exposure)getExposureValue:(int)index;

@end

NS_ASSUME_NONNULL_END
