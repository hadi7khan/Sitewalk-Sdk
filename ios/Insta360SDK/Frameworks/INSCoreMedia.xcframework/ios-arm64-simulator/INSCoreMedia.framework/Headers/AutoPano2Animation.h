////
////  AutoPano2Animation.h
////  INSCoreMedia
////
////  Created by 王天宝 on 2024/8/12.
////  Copyright © 2024 insta360. All rights reserved.
////
//
//#ifndef AutoPano2Animation_h
//#define AutoPano2Animation_h
//#import "AutoPano2Common.h"
//
//
//struct sFov; // Forward declaration
//@interface Pano2Data : NSObject
//
//@property (nonatomic, strong) INSProjectionInfo *projectionInfo;
//@property (nonatomic, strong) INSApeiEuler *originEuler;
//@property (nonatomic, strong) NSString *filePath;
//@property (nonatomic) RatioEnum ratio;
//@property (nonatomic) double srcTime;
//@end
//
//
//
//@interface AutoPano2Animation : NSObject<INSPlugableAnimation>
//
//- (instancetype)initWithString:(NSString *)str;
//- (NSArray<Pano2Data *> *)fetchPano2DataForTime:(double)srcTimeMs ratio:(RatioEnum)ratio;
//- (void)updateRatio:(RatioEnum)ratio;
//- (void)setSelectedPano2Data:(Pano2Data *)selectedData;
//@property (nonatomic) RatioEnum curRatio;
//@property (nonatomic,strong)Pano2Data *_selectedPano2Data;
//@end
//
//
//
//#endif /* AutoPano2Animation_h */
