#import "INSiPhoneExtraInfo.h"
#import "INSiPhoneGyroData.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSiPhoneExtraInfoWrite : NSObject

-(instancetype)init NS_UNAVAILABLE;
-(instancetype)initWithPath:(NSString*)path;

/// 添加 gyro 数据，数据个数等于 gyroNumToplimit 时会写入文件
-(NSError*_Nullable)appendGyroInfo:(ins_iphone_gyro)gyro;
/// 更新 extraInfo 的文件信息
-(void)setExtraInfo:(INSiPhoneExtraInfo* _Nullable)extraInfo;
/// 将所有数据写入文件，并主动释放内存
-(NSError*_Nullable)commit;

/// 在调用`-appendGyroInfo`前设置，达到gyroNumToplimit即将gyro数据写进文件
@property(nonatomic)int gyroNumToplimit;

@end

NS_ASSUME_NONNULL_END
