//
//  Header.h
//  INSCoreMedia
//
//  Created by zhou on 2024/3/9.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSProposalParser_h
#define INSProposalParser_h

#import "INSProposalsBuffer.h"
#import "INSAsset.h"
#import "INSVideoAsset.h"
#import "INSRuntimeStabilizer.h"
#import "INSFilterMaterials.h"
NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSProposalType) {
    Forward = 0,
    Hero = 1,
    BigBoom = 2,
    Saliency = 3,
};

@interface INSProposalParserConfig : NSObject

// asset, 需要先parse/open过
@property(nonatomic) INSAsset *asset;
@property(nonatomic) INSProposalsBuffer *forwardBuffer;
@property(nonatomic) INSProposalsBuffer *panoEditorBuffer;
@property(nonatomic) NSURL* cloudAnalyzeUrl;

// 取主角视角时需要
@property(nonatomic, nullable) INSStabilizer* stabilizer;

@end

@interface INSProposalParser : NSObject

-(instancetype) initWithCongfig : (INSProposalParserConfig *) config;
-(bool) parseAllData;

-(nullable NSArray<INSTrackerSequence*>*) getSequenceByType : (INSProposalType) type;

-(nullable INSFilterMaterials*) getFilterMaterials;

+ (GLKQuaternion) getQuatFromSeq:(NSArray<INSTrackerSequence*>*) seq time:(double) time;

+(bool) writeJsonToPath:(NSURL *) path sequences:(NSArray<INSTrackerSequence*>*) sequenecs;

+(nullable NSArray<INSTrackerSequence*>*) readJsonFromPath:(NSURL *) path;


@end

NS_ASSUME_NONNULL_END


#endif /* INSProposalParser_h */
