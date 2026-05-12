//
//  INSFileManAlgo.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/4/10.
//  Copyright © 2025 insta360. All rights reserved.
//
#ifndef INSFileMan_ALGO_h
#define INSFileMan_ALGO_h
#import <Foundation/Foundation.h>

typedef NSString *INSFileManAlgorithm NS_STRING_ENUM;

static INSFileManAlgorithm const INSFileManAlgorithm_AutoPanoFront = @"auto_pano_front";
static INSFileManAlgorithm const INSFileManAlgorithm_AutoPanoFilter = @"auto_pano_filter";
static INSFileManAlgorithm const INSFileManAlgorithm_AutoPanoFrame = @"AutoFrame";
static INSFileManAlgorithm const INSFileManAlgorithm_Apei = @"apei";
static INSFileManAlgorithm const INSFileManAlgorithm_ForwardDirection = @"forward_direction";
static INSFileManAlgorithm const INSFileManAlgorithm_HeroV2Follow = @"hero_v2_follow";
static INSFileManAlgorithm const INSFileManAlgorithm_HybridEdit = @"hybrid_edit";

#endif