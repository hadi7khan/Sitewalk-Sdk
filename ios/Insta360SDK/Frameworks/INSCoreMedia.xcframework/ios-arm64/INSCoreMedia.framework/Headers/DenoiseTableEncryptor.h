//
//  DenoiseTableEncryptor.h
//  INSCoreMedia
//
//  Created by Jormungand on 2024/9/3.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface DenoiseTableEncryptorWrapper : NSObject

/**
 * @brief 加密方法，但 app 不必调用，加密由产品使用加密工具完成
 * @param originString 原始字符串
 * @param password 密码
 * @return 加密后的字符串
 */
- (NSString *)encryptString:(NSString *)originString withPassword:(NSString *)password;

/**
 * @brief 解密方法
 * @param encryptedString 加密的字符串
 * @param password 密码
 * @return 解密后的字符串，可能为空，为空则降噪时 paramStr 直接传空
 */
- (NSString *)decryptString:(NSString *)encryptedString withPassword:(NSString *)password;

- (NSArray<NSDictionary *> *)decryptJSONFilesInDirectory:(NSString *)directoryPath withPassword:(NSString *)password;

- (NSDictionary *)decryptSingleJSONFile:(NSString *)filePath withPassword:(NSString *)password;

- (NSString *)generateDenoiseConfigWithParams:(NSString *)params projectInfo:(NSString *)projectInfo parmaType:(NSString *)paramType;

@end

NS_ASSUME_NONNULL_END
