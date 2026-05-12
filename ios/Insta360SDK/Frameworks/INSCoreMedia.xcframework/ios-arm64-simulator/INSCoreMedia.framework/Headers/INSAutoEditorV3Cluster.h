//
//  Header.h
//  INSCoreMedia
//
//  Created by dml on 2023/10/11.
//  Copyright © 2023 insta360. All rights reserved.
//

#import "INSAutoEditorV3.h"

@interface INSAutoEditorV3RecoderTime : NSObject

@property (nonatomic) int year;
@property (nonatomic) int month;
@property (nonatomic) int day;

@property (nonatomic) int hour;
@property (nonatomic) int minute;
@property (nonatomic) int second;

@end


typedef NS_ENUM(NSInteger, INSAutoEditorV3ClulsterType) {
    INSAutoEditorV3ClulsterTypeAlgorithm = 0,   // 算法生成的推送簇
    INSAutoEditorV3ClulsterTypeApp = 1,         // app 生成的推送簇
};


typedef NS_ENUM(NSInteger, INSAutoEditorV3RecStatus) {
    INSAutoEditorV3RecStatusSuccess = 0,                // 推荐成功
    INSAutoEditorV3RecStatusFailVideoNotEnough = 1,     // 视频数量不足导致推荐失败
    INSAutoEditorV3RecStatusFail_SectionRepeated = 2,   // 视频输出的片段，与之前输出片段的重复度过高，导致推荐失败
};



@interface INSAutoEditorV3ClusterItem : NSObject

@property (nonatomic, copy) NSString * name;                               // 视频名称
@property (nonatomic, strong) INSAutoEditorV3RecoderTime *recorderTime;      // 拍摄时间，包括年月日时分秒
@property (nonatomic) float duration;                                        // 视频时长，以秒为单位

// app 需要先校验 serialized_result 是否合法，合法的才能送給算法聚类
@property (nonatomic) INSAutoEditorV3MiddleResult *middleResult;             // 视频原始分析数据，可以解析成得分、片段 (存储InputBuffer)
@property (nonatomic) NSArray<INSAutoEditorV3Section*>* sections;            // 该视频输出的片段


@end


@interface INSAutoEditorV3Cluster : NSObject

@property (nonatomic, strong) NSArray<INSAutoEditorV3ClusterItem*> * clusterItems;   // 簇里的各个视频信息
@property (nonatomic) INSAutoEditorV3ClulsterType type;                          // 簇类型，app 生成的或者算法生成的
@property (nonatomic) BOOL repeated;
@property (nonatomic) float clusterDuration;

@end



@interface INSAutoEditorV3RecResult : NSObject

@property (nonatomic, strong) NSArray<INSAutoEditorV3Cluster*>* outPutClusters;     // 输出的多个聚类结果，按优先级排序
@property (nonatomic) INSAutoEditorV3RecStatus status;                              // 推荐状态，当输出簇非空时，该值为 success，否则为对应的失败原因
@property (nonatomic, copy) NSString *message;                                    // 用于输出其他额外信息，如推荐原因或者具体失败原因等

@end


@interface INSAutoEditorV3RecInput : NSObject

@property (nonatomic, strong) NSArray<INSAutoEditorV3ClusterItem*> * inputClusterItems;     // 原始的输入视频信息
@property (nonatomic, strong) NSArray<INSAutoEditorV3Cluster*>* historyClusters;            // 历史推送的聚类结果，该聚类结果中的 ClusterItem 的 section_vector 需要设置

@property (nonatomic) BOOL isDebug;

@end


#pragma mark - INSAutoEditorV3RecommendCluster

@interface INSAutoEditorV3RecommendCluster : NSObject

+ (INSAutoEditorV3RecResult*)recommendClusterWithInput:(INSAutoEditorV3RecInput*)recInput error:(NSError**)error;

@end
