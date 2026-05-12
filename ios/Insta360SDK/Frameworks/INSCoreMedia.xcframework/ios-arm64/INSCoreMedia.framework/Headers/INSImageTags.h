//
//  INSVideoTagger.h
//  INSCoreMedia
//
//  Created by Mac on 2021/8/9.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class INSGyroPBPlayer;

typedef NS_ENUM(NSInteger, INSTaggerType) {
    INSTaggerDoubleFishEye, // 双鱼眼视频
    INSTaggerWideAngle, // 广角视频
    INSTaggerNormal, // 普通视频
    INSTaggerEquirection, // 展开后的2:1全景
};

typedef NS_ENUM(NSInteger, INSModelType) {
    INSCoreml,
    INSMNN,
};

@interface INSImageTagsConfiguration : NSObject
@property (nonatomic) INSTaggerType imageType;
// 模型路径列表
@property(nonatomic, nonnull,copy) NSArray<INSModelIDPath*>* modelIDPathList;
@property (nonatomic) int width; // 希望传给算法的图片宽度和高度，双鱼眼视频2:1，广角和普通视频1:1、16:9、9:16等均可
@property (nonatomic) int height;
@property (nonatomic, copy) NSString *offset;
@property (nonatomic, strong) INSGyroPBPlayer *gyroPlayer;
@property (nonatomic) double xFov;
@property (nonatomic) double distance;
@property (nonatomic, copy) NSString *cacheDir; // 输出json和debug图片的目录，以'/'结尾
@property (nonatomic) bool enableCaculateTime;
@property (nonatomic) bool enableSaveImage;
@property (nonatomic) INSModelType model_type;
@end

@interface INSImageTagsResult : NSObject
- (instancetype) initWithName:(NSString*)name score:(NSNumber*)score;
@property (nonatomic, copy) NSString* clsNames;
@property (nonatomic) NSNumber* scores;
@end

@interface INSImageTagsResultList : NSObject
@property (nonatomic) NSMutableArray<INSImageTagsResult*> *list;
@end

@interface INSImageTags : NSObject

- (instancetype) init NS_UNAVAILABLE;
- (instancetype) initWithConfiguration:(INSImageTagsConfiguration*)config;
- (nullable INSImageTagsResultList *) processImage:(INSPlayerImage*)image; // 传入一幅图像
@end



NS_ASSUME_NONNULL_END
