#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneFrameInfoData : NSObject

-(void)appendiPhonetimestamp:(double)timestamp xfov:(double)xfov yfov:(double)yfov zoom:(float)zoom;

-(NSInteger)getFrameInfoDataCount;

@end

NS_ASSUME_NONNULL_END
