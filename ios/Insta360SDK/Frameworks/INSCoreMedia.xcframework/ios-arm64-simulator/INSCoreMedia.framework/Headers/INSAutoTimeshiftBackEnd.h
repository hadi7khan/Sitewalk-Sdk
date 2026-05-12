//
//  INSAutoTimeshiftBackEnd.h
//  INSCoreMedia
//
//  Created by zhou on 2024/2/22.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSAutoTimeshift_h
#define INSAutoTimeshift_h

#import <Foundation/Foundation.h>
#import "INSAsset.h"
#import "INSVideoAsset.h"
#import "INSTrackerSequence.h"
#import "INSProposalsBuffer.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSAutoTimeshiftConfig : NSObject

@property(nonatomic) INSAsset *asset;

@property(nonatomic) INSProposalsBuffer *forwardBuffer;

@property(nonatomic) INSProposalsBuffer *panoEditorBuffer;

@property(nonatomic) bool isDebug;

@property(nonatomic) NSURL *debugJsonPath;

@end

@interface INSAutoTimeshiftBackEnd : NSObject

-(instancetype) initWithCongfig : (INSAutoTimeshiftConfig *) config;
-(void) setCloudAnalyzeUrl: (NSURL*) url;
-(void) parseAllData;
-(bool) isValid;

-(NSArray<INSTrackerSequence*>*) getDirectionSequences;
-(NSArray<INSTrackerSequence*>*) getSaliencySequences;
-(NSArray<INSTrackerSequence*>*) getUpviewSequences;
-(NSArray<INSTrackerSequence*>*) getSymmetricSequences;

+(bool) writeJsonToPath:(NSURL *) path sequences:(NSArray<INSTrackerSequence*>*) sequenecs;
+(nullable NSArray<INSTrackerSequence*>*) readJsonFromPath:(NSURL *) path;
@end

@interface INSAutoTimeshiftTestUtil : NSObject

+ (GLKQuaternion) getQuatFromSeq:(NSArray<INSTrackerSequence*>*) seq time:(double) time;

@end

NS_ASSUME_NONNULL_END

#endif /* Header_h */
