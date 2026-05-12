//
//  INSPreviewerInput.h
//  INSCoreMedia
//
//  Created by 那强 on 2023/5/5.
//  Copyright © 2023 insta360. All rights reserved.
//


#import "INSPreviewer3.h"
#import "INSPreviewer2.h"
#import "INSFileClip.h"
#import "INSImageClip.h"

#import <Foundation/Foundation.h>


NS_ASSUME_NONNULL_BEGIN

@interface INSPreviewerInput : NSObject <INSDisplayDelegate>


@end


//#include <Render/Prototype/previewer_media_input.h>
//
//namespace fcp {
//
//class INSPreviewerInput : public PreviewerMediaInput {
//
//public:
//    INSPreviewerInput(INSPreviewer3 *previewer):previewer_(previewer){
//
//    };
//
//    INSPreviewerInput()
//    ~INSPreviewerInput() {};
//private:
//    INSPreviewer3 *previewer_;
//};
//
//}

NS_ASSUME_NONNULL_END
