//
//  InsRegisterLogCallback.h
//  LogTool
//
//  Created by caipeng on 2023/4/9.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSRegisterLogCallback : NSObject

typedef NS_ENUM(NSInteger, InsLogLevel) {
    INS_LOG_TRACE = 0,
    INS_LOG_DEBUG = 1,
    INS_LOG_INFO  = 2,
    INS_LOG_WARN  = 3,
    INS_LOG_ERROR = 4,
    INS_LOG_FATAL = 5
};

typedef NS_ENUM(NSInteger, InsLogKind) {
    LOG_CONSOLE = 1 << 0,
    LOG_FILE = 1 << 1,
    LOG_ALL = LOG_CONSOLE | LOG_FILE
};

@property (nonatomic, copy) void(^logCallback)(NSString *tag, InsLogLevel level, NSString *fileName, NSString *funcName, int line, NSString *message);
@property (nonatomic, copy) void(^logCallbackBmg)(InsLogLevel level, NSString *message);

@property (nonatomic, copy) void(^defaultLogCallback)(NSString *message);

+ (instancetype)shareInstance;

/**
     1, 如果配置log包含文件输出，需要设置文件路径
     2, 设置输出log级别，大于等于该级别的log将会输出
 */
- (void)configLogKind:(InsLogKind)kind minLogLevel:(InsLogLevel)level optionalFullFilePath:(NSString * __nullable)fullFilePath;

/**
  注册Custom log接收的回调
*/
- (void)registerLogCallBack:(void(^)(NSString *_Nonnull tag, InsLogLevel level, NSString * _Nonnull fileName, NSString * _Nonnull funcName, int line, NSString *_Nonnull message))block;
- (void)registerLogCallBackBmg:(void(^)(InsLogLevel level,NSString *_Nonnull message))block;

@end

NS_ASSUME_NONNULL_END
