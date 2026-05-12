//
//  INSSequenceAnalysisStandAlone.h
//  INSCoreMedia
//
//  Created by  Moonstar on 2022/11/2.
//  Copyright © 2022 insta360. All rights reserved.
//



#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>


NS_ASSUME_NONNULL_BEGIN

@class INSiPhoneExtraInfo;
@class INSSequenceResult;


@interface INSSequenceAnalysisStandAlone : NSObject

- (instancetype)initWithIPhoneExtraInfo:(INSiPhoneExtraInfo *)iPhoneExtraInfo;

- (void) runSequenceAnalysisProcess;

- (NSArray<INSSequenceResult*>* _Nullable)getFrameMagnification;

@end


NS_ASSUME_NONNULL_END
