//
//  INSRenderExporter2RenderSession.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/1/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class INSExporter2Info;
@class INSExporter2Source;

@interface INSExporter2Session : NSObject 

@property (nonatomic, readonly) INSExporter2Info* exporterInfo;

@property (nonatomic, readonly) INSExporter2Source *dataSource;

- (instancetype) initWithDataSources:(INSExporter2Source *)dataSource exporterInfo:(INSExporter2Info *)exporterInfo;

- (void)shutdown;

@end

NS_ASSUME_NONNULL_END
