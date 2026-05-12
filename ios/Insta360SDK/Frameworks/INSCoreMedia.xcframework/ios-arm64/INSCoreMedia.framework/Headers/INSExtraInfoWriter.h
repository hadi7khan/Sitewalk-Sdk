//
//  INSExtraInfoWriter.h
//  INSCoreMedia
//
//  Created by zhou on 2024/9/19.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSExtraInfoWriter_h
#define INSExtraInfoWriter_h

#import <Foundation/Foundation.h>
#import "INSAsset.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSExtraInfoWriterConfig : NSObject

@property(nonatomic, copy) NSString *filePath;
@property(nonatomic) INSAsset *srcAsset;
@property(nonatomic, nullable) NSData *cloudVideoInfo;
@property(nonatomic, nullable) INSTimeMap *timeMap;

@end

@interface INSExtraInfoWriter : NSObject

-(instancetype) initWithConfig: (INSExtraInfoWriterConfig *)config;
-(NSError*_Nullable) process;

@end

NS_ASSUME_NONNULL_END

#endif /* INSExtraInfoWriter_h */
