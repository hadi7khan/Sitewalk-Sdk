//
//  INSForwardAnalyze.h
//  INSCoreMedia
//
//  Created by moonstar on 2023/9/22.
//  Copyright © 2023 insta360. All rights reserved.
//


#import <Foundation/Foundation.h>
#import "INSVideoAsset.h"
#import "INSStabilizer.h"
#import "INSSampleGroup.h"


NS_ASSUME_NONNULL_BEGIN

@interface INSForwardAnalyzeConfig : NSObject

@property (nonatomic, nonnull, strong) INSVideoAsset *videoAsset;

@property (nonatomic, nonnull, strong) INSStabilizer *stabilizer;

@property (nonatomic) bool visualDebug;

@property (nonatomic) bool timecostDebug;

@property (nonatomic,nonnull, copy) NSString* serializerProtubuf; 	///# 生成的protobuf序列化的文件的全路径

@end




@interface INSForwardAnalyze : NSObject

-(instancetype) initWithConfig:(INSForwardAnalyzeConfig*)config;

-(NSError* _Nullable) analyzeSampleGroup:(INSSampleGroup*)sampeGroup;

-(NSError* _Nullable) finish;

-(void)close;

@end









NS_ASSUME_NONNULL_END
