//
//  INSAutoBgmAnalyzeEncapsulation.h
//  INSCoreMedia
//
//  Created by dml on 2024/11/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <GLKit/GLKit.h>

#import "INSDeepAutoEditorWrapData.h"
#import "INSRenderModelType.h"
#import "INSDeepAutoEditorWrapData.h"
#import "INSDeepAutoBgmWrapData.h"
#import "INSExtraMetadata.h"

NS_ASSUME_NONNULL_BEGIN

//typedef NS_ENUM(NSInteger, INSPanoRecordType);

@interface INSAutoBgmAnalyzeInfo : NSObject

@property(nonatomic, strong) NSArray<NSString*>* urls;
@property(nonatomic) int analyzerCount;
@property(nonatomic) int videoDurationMs;

@property(nonatomic) int renderWidth;
@property(nonatomic) int renderHeight;

@property(nonatomic, copy) NSString* offset;
@property(nonatomic, copy) NSString* stabilizerPath;

@property (nonatomic) INSPanoRecordType panoRecordType;
@property (nonatomic) int videoTrackCount;
@property (nonatomic) BOOL reverseVideoTrackOrder;
@property (nonatomic) BOOL secondStreamEnabcle;     // 副码流置为 true
@property (nonatomic) INSImageLayout imageLayoutType;
@property (nonatomic) INSImageLayout secondLayoutType;
@property (nonatomic) INSDisplayType renderModelType;

@property (nonatomic) void(^rateCallBack)(float rate);  // 进度回调

@property (nonatomic)BOOL isDebug;
@property(nonatomic, copy) NSString* debugPath;

@property (nonatomic, strong) NSArray<INSModelIDPath*>* modelIDPathList;    // 保存模型ID和路径的数组

@end

@interface INSAutoBgmAnalyzeEncapsulation : NSObject


-(nullable NSError*)loadInfo:(INSAutoBgmAnalyzeInfo *)info;

-(nullable NSError*)run;

-(nullable INSDeepAutoBgmResult*)getResult:(NSError**)result;

-(void)cancel;

/***
 * 自测使用
 */
- (void)test;

@end


NS_ASSUME_NONNULL_END
