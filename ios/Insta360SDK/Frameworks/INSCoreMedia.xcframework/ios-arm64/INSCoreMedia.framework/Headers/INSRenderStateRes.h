//
//  INSRenderStateRes.h
//  INSCoreMedia
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSPreviewDenoiseType) {
    INSPreviewDenoiseTypeNone,
    INSPreviewDenoiseTypeSingleDenoise,
    INSPreviewDenoiseTypeBlockDenoise,
};

@interface INSRenderStateRes : NSObject

- (instancetype) init NS_UNAVAILABLE;
@property (nonatomic, readonly) INSPreviewDenoiseType previewDenoiseType;

@end


NS_ASSUME_NONNULL_END
