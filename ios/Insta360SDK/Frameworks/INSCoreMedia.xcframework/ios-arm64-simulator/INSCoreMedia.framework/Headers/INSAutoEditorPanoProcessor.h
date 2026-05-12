//
//  INSAutoEditorPanoProcessor.h
//  INSCoreMedia
//
//  Created by HFY on 2022/7/23.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSSceneModelMap.h"
#import "INSFilterMaterials.h"
NS_ASSUME_NONNULL_BEGIN

@class INSTrackerSequence;
@class INSExtraGyroData;
@class INSGyroPBPlayer;
@class INSAutoEditorPanoFilm;

typedef NS_ENUM (NSInteger, INSAutoEditorPanoProcessorErrorCode) {
    INSAutoEditorPanoProcessorErrorCodeUnknown = 0,
    INSAutoEditorPanoProcessorErrorCodeInvalidDataSource = -10001,
    INSAutoEditorPanoProcessorErrorCodeInvalidCacheDir = -10002,
    INSAutoEditorPanoProcessorErrorCodeAlgothrimFailed = -10003,
    INSAutoEditorPanoProcessorErrorCodeAlgothrimCanceled = -10004,
};

@interface  INSAutoEditorPanoDataSource : NSObject

@property (nonatomic) NSArray <NSURL *> *urls;

@property (nonatomic, copy) NSString *sourceVideoIdentifier;

@property (nonatomic) int64_t mediaFileSize;

@property (nonatomic) double frameRate;

@property (nonatomic) double totalDurationMs;

@property (nonatomic) double totalFrameId;

@property (nonatomic, nullable, copy) NSString *offset;

@property (nonatomic) INSGyroPBPlayer *gyroPlayer;

@property (nonatomic) INSTrackerSequence* directionSequence;

@property (nonatomic) NSArray <INSTrackerSequence *> *saliencySequences;

@property (nonatomic) NSArray <INSTrackerSequence *> *multiTargetSequences;

@property (nonatomic) NSArray <INSTrackerSequence *> *heroSequences;

@property (nonatomic) INSFilterMaterials *filterMaterials;

@end



@interface  INSAutoEditorPanoProcessorConfiguration : NSObject

@property (nonatomic, copy) NSString *outputJsonPath;

@property (nonatomic, copy) NSString *outputStapleJsonPath;

@property (nonatomic, copy) NSString *cacheDir;

@property (nonatomic) BOOL debugOn;

@property (nonatomic, copy) NSString *debugOutputDir;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

// 如果使用旧版大爆炸解析的流程这里设置NO
@property(nonatomic) BOOL versionManagement;

@end


@interface INSAutoEditorPanoProcessor : NSObject

@property (nonatomic, readonly) INSAutoEditorPanoProcessorConfiguration *configuration;

@property (nonatomic, readonly) NSArray <INSAutoEditorPanoDataSource *> *dataSources;

- (instancetype)initWithConfiguration:(INSAutoEditorPanoProcessorConfiguration *)configuration dataSources:(NSArray <INSAutoEditorPanoDataSource *> *)dataSources;


/// 非阻塞接口，内部切线程执行主要逻辑，调用者注意阻塞调用流程，防止出现资源被释放
/// @param progress 进度回调 在子线程执行  0.0 ~ 1.0， 更新UI注意切到主线程
/// @param completion 结束回调 在子线程抛出
/// error != nil 表示出错，errorCode see @INSAutoEditorPanoProcessorErrorCode ,此时film为空； 反之，error为nil， film有效，表示正确
- (void)runWithProgresss:(void(^)(double))progress completion:(void(^)(NSError * _Nullable error, INSAutoEditorPanoFilm * _Nullable film))completion;


/// 阻塞方法，使用结束或者停止上述流程**必须** 调用shutdown， 会等待子线程中当前任务执行结束，函数才会返回;
/// 不能在runWithProgresss:completion:的回调事件所在的线程中执行，会引起死锁
- (void)shutdown;

@end

NS_ASSUME_NONNULL_END
