//
//  INSShellRecDataParser.hpp
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2023/12/15.
//  Copyright © 2023 insta360. All rights reserved.
//
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <INSCoreMedia/INSPlayerImage.h>
NS_ASSUME_NONNULL_BEGIN
@interface INSShellRecDataParser : NSObject

@property (nonatomic, strong) NSData* shellRecData;

-(instancetype)initWithShellRecData:(NSData*)shellRecData;

-(nullable NSMutableArray<INSPlayerImage *>*)getShellRecognitionImage:(NSError * _Nullable * _Nullable)error;

-(void) getShellRecognitionImageII;

-(void)getShellRecognitionImageIII;
@end
NS_ASSUME_NONNULL_END
  
