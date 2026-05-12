//
//  INSCameraJsonFunctionHandle.h
//
//  Created by dml on 2025/1/22.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>


@interface INSCameraJsonProto : NSObject

@property(nonatomic) NSString *_Nullable protoName ;

- (int)getIntValueWithAttrName:(NSString *_Nonnull)attrName error:(NSError * _Nullable *_Nonnull)error;

- (NSString* _Nullable)getStringWithAttrIntValue:(int)intValue error:(NSError * _Nullable * _Nonnull)error;

- (NSArray<NSNumber*>* _Nullable)getIntValues;

@end


@interface INSCameraJsonProtoHandle : NSObject

- (NSError* _Nullable)loadJsonByPath:(NSString* _Nonnull)path;

- (INSCameraJsonProto* _Nullable)getCameraProtoDataWithProtoName:(NSString* _Nonnull)protoName error:(NSError* _Nullable * _Nonnull)error;

@end
