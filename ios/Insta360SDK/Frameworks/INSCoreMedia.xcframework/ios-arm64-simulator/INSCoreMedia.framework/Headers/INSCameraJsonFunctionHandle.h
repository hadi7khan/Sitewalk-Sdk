//
//  INSCameraJsonFunctionHandle.h
//
//  Created by dml on 2025/1/22.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>




@interface INSCameraJsonFunctionHandle : NSObject

- (nullable NSError*)loadJsonByPath:(nonnull NSString*)path;

- (nullable NSArray<NSString*>*)fetchLensTypes;

- (nullable NSArray<NSString*>*)fetchModelsForLensType:(nonnull NSString*)lensType;
- (nullable NSArray<NSString*>*)fetchModelsForLensType:(nonnull NSString*)lensType captureType:(nonnull NSString*)captureType;

- (nullable NSArray<NSString*>*)fetchSupportAttrsForLensType:(nonnull NSString*)lensType mode:(nonnull NSString*)mode;
- (nullable NSArray<NSString*>*)fetchAttrsDepenOnMessageForLensType:(nonnull NSString*)lensType mode:(nonnull NSString*)mode attar:(nonnull NSString*)attar;
- (nullable NSArray<NSString*>*)fetchDefaultAttarValuesForLensType:(nonnull NSString*)lensType mode:(nonnull NSString*)mode attar:(nonnull NSString*)attar;
- (nullable NSArray<NSString*>*)fetchDependAttarValuesForLensType:(nonnull NSString*)lensType mode:(nonnull NSString*)mode attar:(nonnull NSString*)attar dependMessage:(nonnull NSString*)dependMessage;


@end
