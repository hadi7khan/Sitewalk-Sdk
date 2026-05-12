#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#import "INSCoreMediaSDK.h"
#import <INSCoreMedia/INSSceneModelMap.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSApeiModelType) {
    INSApeiModelTypeBestView = 0,
};

@interface INSApeiModelManager : NSObject

+ (instancetype)getInstance;

- (int)load:(INSApeiModelType)modelType withPath:(NSString *)modelPath;

- (int)load:(INSApeiModelType)modelType withModelPaths:(NSArray<INSModelIDPath*>*)modelPaths;

- (BOOL)unload:(INSApeiModelType)modelType;

- (BOOL)check:(INSApeiModelType)modelType;

@end

NS_ASSUME_NONNULL_END
