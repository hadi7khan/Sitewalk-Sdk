//
//  INSAnimationParams.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/5/15.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSBvaViewAspect) {
    INSViewAspectWide = 1,         // 16:9
    INSViewAspectFourToThree = 2,  // 4:3
    INSViewAspectAnamorphic = 4,   // 2.35:1
    INSViewAspectVertical = 8,     // 9:16
    INSViewAspectSquare = 16,      // 1:1
    INSViewAspectThreeToFour = 32, // 3:4
    INSViewAspectUnknown = 64
};

static inline float INSBvaViewAspectOfValue(INSBvaViewAspect aspect) {
    switch (aspect) {
        case INSViewAspectWide:
            return 16.0 / 9.0;
        case INSViewAspectFourToThree:
            return 4.0 / 3.0;
        case INSViewAspectAnamorphic:
            return 2.35;
        case INSViewAspectVertical:
            return 9.0 / 16.0;
        case INSViewAspectSquare:
            return 1.0;
        case INSViewAspectThreeToFour:
            return 3.0 / 4.0;
        default:
            return -1.0; // Unknown
    }
}

static inline INSBvaViewAspect INSBvaViewAspectFromFloat(float aspect) {
    const float epsilon = 0.01;

    if (fabsf(aspect - (16.0 / 9.0)) < epsilon) {
        return INSViewAspectWide;
    } else if (fabsf(aspect - (4.0 / 3.0)) < epsilon) {
        return INSViewAspectFourToThree;
    } else if (fabsf(aspect - 2.35) < epsilon) {
        return INSViewAspectAnamorphic;
    } else if (fabsf(aspect - (9.0 / 16.0)) < epsilon) {
        return INSViewAspectVertical;
    } else if (fabsf(aspect - 1.0) < epsilon) {
        return INSViewAspectSquare;
    } else if (fabsf(aspect - (3.0 / 4.0)) < epsilon) {
        return INSViewAspectThreeToFour;
    } else {
        return INSViewAspectVertical;
    }
}

typedef NS_ENUM(NSInteger, FCPAnimationType) {
    FCPAnimationTypeApeiSection = 0,
};

@protocol FCPAnimationParams <NSObject>

@required
- (nullable NSDictionary * )toDictionary;
- (FCPAnimationType)animationType; // 添加动画类型方法

@end

@interface FCPApeiSectionAnimationParams : NSObject <FCPAnimationParams>

@property (nonatomic, assign) int sectionId;
@property (nonatomic, assign) double fps;
@property (nonatomic, assign) INSBvaViewAspect viewAspect;
@property (nonnull, nonatomic, copy) NSString* filePath;


@end

NS_ASSUME_NONNULL_END
