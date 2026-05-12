//
//  INSApeiOneShotInput.h
//  INSCoreMedia
//
//  Created by Xiaoying Zhai on 2024/12/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSApeiVideoParams.h"
#import "INSApeiModelResult.h"

@interface INSApeiOneShotInput : NSObject

@property (nonatomic, strong) INSApeiVideoParams *params;  // 视频参数
@property (nonatomic, strong) NSDictionary<NSNumber *, NSArray<INSApeiModelResult *> *> *apeiData;  // 类似 std::map<int, vector>

- (instancetype)initWithParams:(INSApeiVideoParams *)params
                      apeiData:(NSDictionary<NSNumber *, NSArray<INSApeiModelResult *> *> *)apeiData;

@end
