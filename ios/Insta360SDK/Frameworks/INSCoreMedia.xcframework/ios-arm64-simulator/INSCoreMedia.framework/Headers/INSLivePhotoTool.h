//
//  INSLivePhotoTool.h
//  INSCoreMedia
//
//  Created by 谷瑾之 on 2024/3/1.
//  Copyright © 2024 insta360. All rights reserved.
//

#ifndef INSLivePhotoTool_h
#define INSLivePhotoTool_h

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN
@interface INSLivePhotoTool : NSObject

-(NSError*)generateLivePhotoNew:(NSString*)inputPhotoPath inputVideoPath:(NSString*)inputVideoPath outputPhotoPath:(NSString*)outputPhotoPath outputVideoPath:(NSString*)outputVideoPath identifier:(NSString *)identifier complete:(void (^)(BOOL success, NSString *photoFile, NSString *videoFile, NSError *error))complete;

-(NSError*)generateLivePhoto:(NSString*)inputPhotoPath inputVideoPath:(NSString*)inputVideoPath outputPhotoPath:(NSString*)outputPhotoPath outputVideoPath:(NSString*)outputVideoPath;

@end

NS_ASSUME_NONNULL_END
#endif /* INSLivePhotoTool_h */
