//
//  INSBEEffectResourceHelper.h
//  Effect
//
//  Created by qun on 2021/5/18.
//

#ifndef BELicenseHelper_h
#define BELicenseHelper_h

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, LICENSE_MODE_ENUM) {
    OFFLINE_LICENSE = 0,
    ONLINE_LICENSE
};

@protocol INSBELicenseProvider <NSObject>
//   {zh} / @brief 授权文件路径     {en} /@brief authorization file path
- (const char *)licensePath;
//   {zh} / @brief 授权文件路径, 更新license     {en} /@brief authorization file path, update
- (const char *)updateLicensePath;
//   {zh} / @brief 授权模式， 0:离线  1:在线     {en} /@brief authorization file path
- (LICENSE_MODE_ENUM) licenseMode;

- (int) errorCode;

/// 可以使用这个方法在AppDelegate中校验。注意一定要配置完各种setParam后再调用，其他方法也是如此。
- (bool)registerLicense;

/// 传入路径使用sdk校验当前filePath下的license能否使用，时间花费很少 4ms左右 iPhone 11
- (bool)checkLicenseOK:(const char *)filePath;

- (bool)deleteCacheFile;

/// 获知当前license能否使用，保存了本单例的errorCode状态，并不会访问SDK或者网络进行校验。
- (bool)checkLicenseResult:(NSString*)msg;

/// 检验验证文件是否存在 保证不在SDK内部联网下载
- (bool) CheckLicensePathWithoutNetWork;

@end

@interface INSBELicenseHelper : NSObject<INSBELicenseProvider>

@property (atomic, readwrite) int errorCode;

@property (atomic, readwrite, copy) NSString* errorMsg;

+(instancetype) shareInstance;



- (void)setParam:(NSString*)key value:(NSString*) value;

@end

#endif /* BELicenseHelper_h */
