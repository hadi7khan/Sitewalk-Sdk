//
//  INSExporter2Video.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/3/28.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class INSClip;
@interface INSExporter2Video : NSObject

@property (nonatomic, readonly) NSArray<INSClip *> *clips;

- (instancetype)initWithClips:(NSArray<INSClip *> *)clips;

@end

NS_ASSUME_NONNULL_END
