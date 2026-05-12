//
//  INSPackConfig.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/3/1.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSPackConfig_h
#define INSPackConfig_h

//
#import "INSVideoAsset.h"
#import "INSSequenceStabilizer.h"
#import "INSAnalyzeConfigBase.h"


NS_ASSUME_NONNULL_BEGIN

@interface PackCallbackResult : NSObject

@property (nonatomic,  assign) int errorCode;
@property (nonatomic, nonnull, copy) NSString *result;
@property (nonatomic, nonnull, copy) NSString *detail;

@end

typedef NS_ENUM(NSInteger, INSPackRequestType) {
    INSPackRequestTypeDownloadMusic = 1,
    INSPackRequestTypeDynamicStabConfig = 2,
    INSPackRequestShouldPushThisFrame = 3,             // 对齐FCP增设索引为0的type
    INSPackRequestPushFrame = 4     // 摘要3.0
};

typedef PackCallbackResult* (^INSPackConfigCallback)(NSInteger requestType, NSString *payloadJson);
typedef bool (^INSPackConfigCallbackID_B)(NSInteger requestType, NSInteger p1, double p2);

@interface INSPackConfig : INSAnalyzeConfigBase
@property (nonatomic, nonnull, strong) INSAsset *videoAsset;
@property (nonatomic, strong, nullable) INSStabilizer *stabilizer;
@property (nonatomic, strong, nullable) NSArray<INSAsset *> *multiAsset;
@property (nonatomic, strong, nullable) NSArray<INSStabilizer *> *multiStabilizer;
- (instancetype)init:(INSAnalyzeAlgoType) type;

- (void)setConfig:(NSObject *)config;
@property (nonatomic, copy, nonnull) NSString *paramsPackJson;

@property (nonatomic, copy, nullable) INSPackConfigCallback callback;
@property (nonatomic, copy, nullable) INSPackConfigCallbackID_B requestCallbackID_B;

@end


NS_ASSUME_NONNULL_END

#endif /* INSPackConfig_h */
