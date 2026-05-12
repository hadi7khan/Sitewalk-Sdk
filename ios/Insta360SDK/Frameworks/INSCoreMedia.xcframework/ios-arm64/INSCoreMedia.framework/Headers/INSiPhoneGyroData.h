//
//  INSiPhoneGyroData.h
//  INSCoreMedia
//
//  Created by HFY on 2020/11/27.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreMotion/CMDeviceMotion.h>

struct ins_iphone_gyro {
    double timestamp;
    double gravity_x;
    double gravity_y;
    double gravity_z;
    double rotation_x;
    double rotation_y;
    double rotation_z;
};

typedef struct ins_iphone_gyro ins_iphone_gyro;


NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneGyroData : NSObject

-(void)appendDeviceMotion:(CMDeviceMotion*)motion;
-(void)appendiPhoneGyro:(ins_iphone_gyro)gyro;

-(NSInteger)getGyroDataCount;
-(ins_iphone_gyro)getGyroValue:(int)index;

@end

NS_ASSUME_NONNULL_END
