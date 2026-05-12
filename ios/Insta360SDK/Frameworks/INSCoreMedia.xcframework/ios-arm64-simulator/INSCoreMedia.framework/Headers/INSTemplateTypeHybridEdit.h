//
//  INSAnalyzeConfigHybridEdit.h
//  INSCoreMedia
//
//  Created by shangyizhou on 2025/5/7.
//  Copyright © 2025 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, INSHybridEditTemplateType) {
    INSHybridEditTemplateTypeCommon = 0, // 若卡点
    INSHybridEditTemplateTypeBeat = 1,   // 强卡点
    INSHybridEditTemplateTypeUGC = 2     // UGC模板
};

NS_ASSUME_NONNULL_END
