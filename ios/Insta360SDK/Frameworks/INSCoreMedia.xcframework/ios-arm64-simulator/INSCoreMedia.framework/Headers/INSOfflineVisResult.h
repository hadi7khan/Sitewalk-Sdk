//
//  INSOfflineVisResult.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2023/9/20.
//  Copyright © 2023 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import "INSExtraEditorData.h"
NS_ASSUME_NONNULL_BEGIN

@interface INSHightLightSection : NSObject
@property (nonatomic) int startPostion;
@property (nonatomic) int endPostion;
@property (nonatomic) int score;

-(instancetype _Nullable) initWithStartPostion:(int)startPostion endPostion:(int)endPostion score:(int)score;

@end

// 平面剪辑3.5新增
@interface INSV35SceneResult : NSObject

@property (nonatomic, copy) NSString *theme;           // 主题大类
@property (nonatomic, copy) NSString *sceneCls;        // top-1 场景分类结果
@property (nonatomic, strong) NSArray<NSString *> *contents; // top-n 场景分类结果
@property (nonatomic, strong) NSArray<NSString *> *envs;     // 环境类别

@end

@interface INSV35SectionResult : NSObject

@property (nonatomic, assign) NSInteger start;
@property (nonatomic, assign) NSInteger end;
@property (nonatomic, strong) NSArray<NSString *> *types;
@property (nonatomic, assign) float score;
@property (nonatomic, copy) NSString *videoStem;

@end

@interface INSV35BackendResult : NSObject

@property (nonatomic, strong) NSArray<INSV35SectionResult *> *sectionResults;
@property (nonatomic, strong) INSV35SceneResult *sceneResult;

@end
// =================================================

@interface INSOfflineVisResult : NSObject

//高光回放片段
@property (nonatomic) NSMutableArray<INSHightLightSection*> *highlightSection;
// V35的高光回放片段
@property (nonatomic) INSV35BackendResult *v35highlightSection;

-(instancetype)init;
-(NSError* _Nullable) GetOfflineVisResult:(INSExtraEditorData*)extraEditorData;
-(NSError* _Nullable) GetOfflineVisV35Result:(INSExtraEditorData *)extraEditorData major:(int32_t)major minor:(int32_t)minor patch:(int32_t)patch;

@end

NS_ASSUME_NONNULL_END
