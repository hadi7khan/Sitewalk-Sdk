//
//  INSFmgPanoStitch.h
//  INSCoreMedia
//
//  Created by dml on 2022/10/31.
//  Copyright © 2022 insta360. All rights reserved.
//

#ifndef INSFmgPanoStitch_h
#define INSFmgPanoStitch_h

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "INSSceneModelMap.h"
//SPHERE, PERSPECTIVE, CYLINDER, PANINI, OMNI
typedef NS_ENUM(NSInteger, INSFmgPanoStitchType){
    INSFmgPanoStitchTypeSphere = 0,
    INSFmgPanoStitchTypePerspective = 1,
    INSFmgPanoStitchTypeCylinder = 2,
    INSFmgPanoStitchTypePanini = 3,
    INSFmgPanoStitchTypeOmni = 4
};


//enum class InputMode {
//    FMG_1X5 = 5,
//    FMG_1X7 = 7,
//    FMG_3X3 = 9,
//    FMG_585 = 18,
//    FMG2_3X3 = 1009,
//    FMG2_585 = 1018,
//    FMG2_7107 = 1025,
//    FMG2_8108 = 1026,
//    WBOARD_3X3 = 1109,
//    LINK2_1X7 = 1207,
//};

typedef NS_ENUM(NSInteger, INSFmgPanoStitchMode){
    INSFmgPanoStitchModeFMG_1X5 = 5,
    INSFmgPanoStitchModeFMG_1X7 = 7,
    INSFmgPanoStitchModeFMG_3X3 = 9,
    INSFmgPanoStitchModeFMG_585 = 18,
    
    INSFmgPanoStitchModeFMG2_3x3 = 1009,
    INSFmgPanoStitchModeFMG2_585 = 1018,
    INSFmgPanoStitchModeFMG2_7107 = 1025,
    INSFmgPanoStitchModeFMG2_8108 = 1026,
    INSFmgPanoStitchModeFMG_1X7_SE = 1007,
    INSFmgPanoStitchModeWBOARD_3X3 = 1109,
    INSFmgPanoStitchModeLINK2_1X7 = 1207,
    INSFmgPanoStitchModeFMG2_7107_SE = 1125
};

@interface INSFmgPanoStitchInfo : NSObject

@property (nonatomic, strong) NSArray<NSString*> *urls;

@property (nonatomic, copy) NSString *outputPath;

@property (nonatomic) int width;
@property (nonatomic) int height;

@property (nonatomic) INSFmgPanoStitchType stitchType;
@property (nonatomic) INSFmgPanoStitchMode stitchMode;

@property (nonatomic) BOOL useMetal;
@property (nonatomic) BOOL refineRotation;
@property (nonatomic) BOOL wide;
@property (nonatomic) BOOL closeAIInpainting;
@property (nonatomic) BOOL stentElimination;


@property (nonatomic) double scale;
@property (nonatomic) double fov;
@property (nonatomic) double projectionDistance;




// 进度回调
@property (nonatomic) void(^fmgProcessCallBack)(float rate);

@end


@interface INSFmgPanoStitch : NSObject

@property (nonatomic) float bottomBlackRatio;

@property (nonatomic, nonnull, strong) NSArray<INSModelIDPath*>* modelIDPathList;    //保存模型ID和路径的数组

-(BOOL)processInfo:(INSFmgPanoStitchInfo*)info;

@end



#endif /* INSFmgPanoStitch_h */
