#import "INSAutoFrameManager.h"

NS_ASSUME_NONNULL_BEGIN
@interface INSAutoFrameSerializer: NSObject

// 序列化成片结果
- (nullable NSError*)serializeMovie:(NSString*)savePath movie:(INSAutoFrameMovie*)movie;

// 反序列化成片结果
- (nullable INSAutoFrameMovie*)deSerializeMovie:(NSString*)savePath;

@end

NS_ASSUME_NONNULL_END
