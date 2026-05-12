//
//  INSCameraJsonFunctionHandle.h
//
//  Created by dml on 2025/1/22.
//  Copyright © 2021 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface INSCameraAttrManagerWrapper : NSObject

// JSON 加载
- (nullable NSError *)loadJsonWithAttrPath:(NSString *)attrPath protoPath:(NSString *)protoPath;

// Lens Type
- (NSArray<NSString *> *)lensTypes;
- (NSString *)currentLensType;
- (void)setLensType:(NSString *)lensType;

// Function Mode
- (NSArray<NSString *> *)functionModes;
- (NSString *)currentFunctionMode;
- (NSInteger)currentFunctionModeIntValue;

- (void)setFunctionModeWithString:(NSString *)mode;
- (void)setFunctionModeWithIndex:(NSInteger)mode;

// 属性管理
- (NSArray<NSString *> *)allSupportedAttributes;
- (NSArray<NSString *> *)attributeOptions:(NSString *)attr;

- (void)setAttrEnumValue:(NSString *)attr intValue:(NSInteger)value;
- (void)setAttrValue:(NSString *)attr stringValue:(NSString *)value;
- (void)setAttrValue:(NSString *)attr intValue:(NSInteger)value;
- (void)setAttrValue:(NSString *)attr doubleValue:(double)value;
- (void)setAttrValue:(NSString *)attr withNumerator:(double)numerator denominator:(double)denominator;

- (nullable NSError *)getAttrEnumIntValue:(NSString *)attr outValue:(NSInteger *)outValue;
- (nullable NSError *)getAttrEnumStringValue:(NSString *)attr outValue:(NSString **)outValue;
- (nullable NSError *)getAttrDoubleValue:(NSString *)attr outValue:(double *)outValue;
- (nullable NSError *)getAttrIntValue:(NSString *)attr outValue:(NSInteger *)outValue;
- (nullable NSError *)getAttrFractionValue:(NSString *)attr numerator:(double *)numerator denominator:(double *)denominator;
- (NSString *)getAttrStringValue:(NSString *)attr;

// 类型操作
- (nullable NSError *)getAttrType:(NSString *)attr outType:(NSInteger *)outType;
- (nullable NSError *)getAllAttrTypes:(NSMutableArray<NSNumber *> *)types;

@end

NS_ASSUME_NONNULL_END
