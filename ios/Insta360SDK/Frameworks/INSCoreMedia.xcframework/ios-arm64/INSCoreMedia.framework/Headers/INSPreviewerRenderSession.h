//
//  INSPreviewerRenderSession.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/4.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSPreviewerInput.h"
#import "INSPreviewerOutput.h"
#import "INSRenderSession.h"
#import "INSSequenceSource.h"
NS_ASSUME_NONNULL_BEGIN

//@interface INSPreviewerRenderSessionConfiguration : NSObject
//
//@end
@class INSRenderTrackingData;
@interface INSPreviewerRenderSession : NSObject <INSRenderSession>

@property (nonatomic, readonly) INSPreviewerInput *mediaInput;

@property (nonatomic, readonly) INSPreviewerOutput *renderOutput;

@property (nonatomic, readonly) INSSequenceSource *sequenceSource;

@property (nonatomic, readonly, weak) id<INSRenderSessionDelegate> delegate;

- (instancetype)initWithMediaInput:(INSPreviewerInput *)mediaInput renderOutput:(INSPreviewerOutput *)renderOutput delegate:(id<INSRenderSessionDelegate>)delegate;

- (INSRenderTrackingData*)GetTrackIngData;

@end

NS_ASSUME_NONNULL_END
