//
//  INSExtraFrameTypeVehicalInfo.h
//  INSCoreMedia
//
//  Created by zhangec on 2025/5/27.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSMediaVehicle.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSExtraFrameTypeVehicleInfoData : NSObject

- (instancetype)initWithVehicleData:(NSData *)tVehicleData;

@property (nonatomic, readonly) NSMutableArray<INSMediaVehicle*>* tVehicleArray;

@property (nonatomic, nullable) NSData* tVehicleRawData;

@end

NS_ASSUME_NONNULL_END
