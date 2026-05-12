//
//  INSAutoPanoCutFrontEnd.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2024/1/18.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

#pragma mark - INSAutoPanoCutBackend
@class INSProposalsBuffer;
@class INSVideoAsset;
@class INSAsset;
@class INSRuntimeStabilizer;

typedef void (^CallbackType)(double progress);

@interface INSAutoPanoCutFrontEnd : NSObject

@property (nullable, nonatomic, strong) INSAsset* asset;
@property (nullable, nonatomic, strong) INSRuntimeStabilizer* runtimeStabilizer;

@property (nonatomic) BOOL debug;
@property (nonatomic, copy) NSString* debugPath;

//-(instancetype)init NS_UNAVAILABLE;

-(instancetype)initWithAsset:(INSAsset*) asset runtimeStabilizer:(INSRuntimeStabilizer*)runtimeStabilizer;

// 解析前进方向proposal 序列化成二进制数据 抛回应用层
-(nullable INSProposalsBuffer*) generateBufferFromForwardProposals;

// 解析结构化数据proposal 序列化成二进制数据 抛回应用层
-(nullable INSProposalsBuffer*) generateBufferFromPanoEditorProposals;


-(void) setConvertForwardCallback:(CallbackType) callback intervalMs : (double) intervalMs progressFactor : (double) progressFactor;

-(void) setConvertEditorCallback:(CallbackType) callback intervalMs : (double) intervalMs progressFactor : (double) progressFactor;

-(void) setCloudAnalyzeUrl: (NSURL*) url;

-(NSError*) setTrimRange:(double)trimStartTime trimEndTime:(double)trimEndTime;

+(bool) hasForwardAndEditorData:(INSAsset *) asset;

+(nullable INSProposalsBuffer*) trimProposalBuffer:(INSProposalsBuffer*)proposalBuffer trimStartFrameId:(int)trimStartFrameId trimEndFrameId:(int)trimEndFrameId error:(NSError**)error;

+(nullable INSProposalsBuffer*) trimProposalBuffer:(INSProposalsBuffer*)proposalBuffer trimStartTimeMs:(int)trimStartTimeMs trimEndTimeMs:(int)trimEndTimeMs fps:(float)fps error:(NSError**)error;

@end

NS_ASSUME_NONNULL_END

