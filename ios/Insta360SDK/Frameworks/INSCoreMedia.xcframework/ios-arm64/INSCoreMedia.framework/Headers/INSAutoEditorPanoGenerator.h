
//
//  INSAutoEditorPanoGenerator.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/4/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "INSAutoEditorPanoWrapData.h"

NS_ASSUME_NONNULL_BEGIN

@class INSAutoEditorPanoResult;
@class INSAutoEditorPanoFilm;
@interface INSAutoEditorPanoGenerator : NSObject

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithAutoEditorPanoFilm:(INSAutoEditorPanoFilm *)film;

/// 必须在调用所有方法之前调用，如果遇到错误，则不能调用其他方法
- (nullable NSError *)prepare;

- (nullable INSAutoEditorPanoResult *)getAutoPanoResult;

@end

NS_ASSUME_NONNULL_END
