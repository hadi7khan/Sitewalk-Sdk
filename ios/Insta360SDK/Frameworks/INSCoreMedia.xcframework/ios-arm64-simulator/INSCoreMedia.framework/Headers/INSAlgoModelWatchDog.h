//
//  BVAModelWatchDog.h
//  INSCoreMedia
//
//  Created by fengqingquan on 2025/6/23.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSAlgoWatchDogModelStatus) {
    INSAlgoWatchDogModelStatusCreated,
    INSAlgoWatchDogModelStatusLoaded,
    INSAlgoWatchDogModelStatusReleased,
    INSAlgoWatchDogModelStatusError
};

@interface INSAlgoWatchDogModelInfo : NSObject

@property (nonatomic, readonly, copy) NSString *path;
@property (nonatomic, readonly, assign) INSAlgoWatchDogModelStatus status;
@property (nonatomic, readonly, assign) NSInteger modelId;

@end


@interface INSAlgoModelWatchDogManager : NSObject

+ (NSDictionary<NSNumber *, INSAlgoWatchDogModelInfo *> *)getAllModels;

@end

NS_ASSUME_NONNULL_END
