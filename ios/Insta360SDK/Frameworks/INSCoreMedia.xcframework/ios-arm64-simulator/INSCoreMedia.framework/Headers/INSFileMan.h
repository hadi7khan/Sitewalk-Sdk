//
//  INSFileMan.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/3/24.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef INSFileMan_h
#define INSFileMan_h

// FileManWrapper.h
#import <Foundation/Foundation.h>
#import "INSFileManAlgo.h"

NS_ASSUME_NONNULL_BEGIN


@interface INSFileMan : NSObject

- (nullable instancetype)initWithTag:(NSString *)tag
                           algorithm:(NSString *)algorithm
                                 error:(NSError **)error;

- (nullable instancetype)initWithTag:(NSString *)tag
                          algorithm:(NSString *)algorithm
                          segStart:(int)segStart
                              segEnd:(int)segEnd
                               error:(NSError **)error;

@property (readonly, nonatomic, copy) NSString *tagDir;
@property (readonly, nonatomic, copy) NSString *completeDir;

- (INSFileMan *)slideOf:(NSString *) algorithm;

- (NSString *)inputDir;
- (NSString *)intermediateDir;
- (NSString *)debugFrameDir;
- (NSString *)interruptCacheDir;
- (NSString *)outputDir;
- (NSString *)algorithmDir;
- (NSString *)perfDir;
- (NSString *)customDir:(NSString *)dirName ;

- (NSString *)inputFile:(NSString *)filename error:(NSError **)error;
- (NSString *)intermediateFile:(NSString *)filename error:(NSError **)error;
- (NSString *)debugFrameFile:(NSString *)filename error:(NSError **)error;
- (NSString *)interruptFile:(NSString *)filename error:(NSError **)error;
- (NSString *)outputFile:(NSString *)filename error:(NSError **)error;
- (NSString *)perfFile:(NSString *)filename error:(NSError **)error;

// MARK: - 静态工具方法
+ (NSString *)joinPath:(NSString *)a with:(NSString *)b;

@end

NS_ASSUME_NONNULL_END
#endif /* INSFileMan_h */
