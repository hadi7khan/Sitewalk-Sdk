//
//  INSGeneratorInput.h
//  INSCoreMedia
//
//  Created by 蔡鹏 on 2023/10/10.
//  Copyright © 2023 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSGeneratorType) {
    INSGeneratorTypeForward,
    INSGeneratorTypeHeroFollow,
    INSGeneratorTypeSaliency,
    INSGeneratorTypeMultiTarget
};

@interface INSGeneratorInput : NSObject

@property (assign) INSGeneratorType type;
@property (nonatomic, strong) NSMutableArray<NSString *> *deserialAnalyseFilePath;

@end

NS_ASSUME_NONNULL_END
