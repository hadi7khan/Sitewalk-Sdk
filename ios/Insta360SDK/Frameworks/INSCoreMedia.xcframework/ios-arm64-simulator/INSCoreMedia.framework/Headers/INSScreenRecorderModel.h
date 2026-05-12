//
//  INSScreenRecorderModel.h
//  INSCoreMedia
//
//  Created by HFY on 2020/4/7.
//  Copyright © 2020 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <GLKit/GLKit.h>

NS_ASSUME_NONNULL_BEGIN

@class PBRecorderModel;
@class PBRecorderModelProperty;

/// somen extra property for model property
@interface INSRecorderModelProperty : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) CGRect targetFlatROI;// normalized

@property (nonatomic) CGPoint targetFlatPoint;// normalized

@property (nonatomic) BOOL validFlag;

// PB转换方法
- (PBRecorderModelProperty *)convertPBObjct;
+ (nullable instancetype)recorderModelPropertyWithPBObjct:(PBRecorderModelProperty *)pbProperty;

@end


@interface INSScreenRecorderModel : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>

@property (nonatomic) double timestamp;

@property (nonatomic) double srcRepeatTimeMs;

@property (nonatomic) CGRect targetScreenROI;

@property (nonatomic) float xFov; // 要使用角度

@property (nonatomic) float distance;

@property (nonatomic) float preRoll; // 要使用角度

@property (nonatomic) GLKQuaternion orientation;

@property (nonatomic) INSRecorderModelProperty *property;
@property (nonatomic, copy) NSString *info;

// PB转换方法
- (PBRecorderModel *)convertPBObjct;
+ (nullable instancetype)screenRecorderModelWithPBObjct:(PBRecorderModel *)pbModel;

-(NSDictionary*)jsonDictionary;

+ (id _Nullable) modelWithJsonDictionary:(NSDictionary*)dic;

+(INSScreenRecorderModel*)slerpModelLeft:(INSScreenRecorderModel*)left right:(INSScreenRecorderModel*)right ratio:(double)ratio;

@end


NS_ASSUME_NONNULL_END
