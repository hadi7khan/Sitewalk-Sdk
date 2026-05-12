//
//  INSAutoPanoCutFilter.h
//  INSCoreMedia
//
//  Created by tian shihe on 2024/4/24.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSAutoPanoCutFilter_h
#define INSAutoPanoCutFilter_h

#import <Foundation/Foundation.h>
#import "INSProposalsBuffer.h"
#import "INSVideoAsset.h"
#import "INSTargetKeeper.h"
NS_ASSUME_NONNULL_BEGIN

@class INSStabilizer;
@interface INSAutoPanoCutFilterConfig : NSObject
@property(nonatomic,nonnull ) INSAsset *asset;
@property(nonatomic,nonnull) INSProposalsBuffer *forwardBuffer;
@property(nonatomic,nonnull) INSProposalsBuffer *panoEditorBuffer;
@property(nonatomic,nonnull) INSStabilizer* stabilizer;
@property(nonatomic, copy) NSString* stabilizerPath;
@property(nonatomic, copy) NSString* debugPath;
@property(nonatomic) bool debugOn;
@property(nonatomic) bool isCut;
@property(nonatomic) NSURL* cloudAnalyzeUrl;
@property(nonatomic) bool isTrim;
@property(nonatomic) float trimStartTimeMs;
@property(nonatomic) float trimEndTimeMs;
@end

@interface INSShotInfo : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>
@property(nonatomic) int targetid;
@property(nonatomic) double startTS;
@property(nonatomic) double endTS;
@property(nonatomic) int shotid;
@property(nonatomic) bool isApeiShot;
@end

@interface INSAutoPanoCutFilterResult : NSObject<NSSecureCoding, NSCopying, NSMutableCopying>
@property(nonatomic, copy) NSString* scene;
@property(nonatomic, copy) NSString* filter;
@property(nonatomic) NSArray<INSShotInfo*>* shotInfoList;
@property(nonatomic,nonnull)NSArray<INSAutoPanoCutTarget*>* targetListForOriginPPS;

@end

@interface INSAutoPanoCutFilterResKit: NSObject<NSCopying, NSMutableCopying>
@property(nonatomic,nonnull) NSMutableArray<INSAutoPanoCutFilterResult*>* res;
@property(nonatomic) int code;
-(bool) serialization:(NSString*) serializePath debugOn:(bool)on;
+(nullable INSAutoPanoCutFilterResKit*) deserialization:(NSString*) serializePath fps:(double)fps;
-(bool)trim:(int)shotid startAt:(double) startMs AndEnd:(double)endMs;
-(bool)removeShot:(int)shotid;
-(int)getMaxShotid;


- (NSArray<INSAutoPanoCutFilterResult*> *)getDisplayShots;
- (NSArray<INSAutoPanoCutFilterResult*> *) getTotalShots;
@end

@interface INSAutoPanoCutFilter : NSObject

-(instancetype) initWithCongfig : (INSAutoPanoCutFilterConfig *) config;

-(nullable INSAutoPanoCutFilterResKit*) filter;
-(void) cancle;
-(void) updateFilterResult:(INSScreenRecorder*) record target:(INSAutoPanoCutTarget*) target filter:(NSString*) filter index:(int)index;
@end

NS_ASSUME_NONNULL_END

#endif /* INSAutoPanoCutFilter_h */
