//
//  INSTransformMergeEffect.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/23.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSTransformFilterType)
{
	INSTransformFilterTypeUnknown               =   -1,
	
	INSTransformFilterTypeAlphaBlend            =    1,
	
	INSTransformFilterTypeLottie                =    2,
    
    INSTransformFilterTypeNvFilter              =    3,
	
	INSTransformFilterTypeSlotMachine			=    4,
	
	INSTransformFilterTypeDefault               =    INSTransformFilterTypeUnknown,
};

@interface INSTransformMergeEffectConfiguration : NSObject

@property(nonatomic) INSTransformFilterType transformFilterType;       /// Transform Filter Type

@property(nonatomic, nullable) NSURL *jsonUrl;                                /// Lottie Filter Json

- (instancetype) initResultDefault;

@end

@class INSTransformMergeEffectConfiguration;

@interface INSTransformMergeEffect : NSObject

-(instancetype) initWithMergeConfig:(INSTransformMergeEffectConfiguration*) info;
                                    
@end

NS_ASSUME_NONNULL_END
