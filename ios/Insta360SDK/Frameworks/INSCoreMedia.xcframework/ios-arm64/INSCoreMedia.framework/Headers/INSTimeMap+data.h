//
//  INSTimeMap+data.h
//  INSCoreMedia
//
//  Created by HFY on 2021/8/25.
//  Copyright © 2021 insta360. All rights reserved.
//

#import "INSTimeMap.h"
#import "INSLookHerePoint.h"
#import "INSScreenRecorder.h"
#import "INSTimeScale.h"
#import "INSTimeRange.h"
#import "INSRecursiveAnimation.h"

NS_ASSUME_NONNULL_BEGIN

@interface INSTimeMap ()

-(NSArray<INSLookHerePoint*>* _Nullable) mapLookHerePoints:(NSArray<INSLookHerePoint*>*)lookHerePoints;
-(NSArray<INSScreenRecorder*>* _Nullable) mapScreenRecorders:(NSArray<INSScreenRecorder*>*)recorders;
-(NSArray<INSTimeScale*>* _Nullable) mapTimeScales:(NSArray<INSTimeScale*>*)timeScales;
-(INSTimeRange* _Nullable)mapTimeRange:(INSTimeRange*)range;
/// 可以传入任意一个层级的animation节点，此方法会递归遍历子节点。会返回当前层级的根节点。
/// 如果时间超出了范围，此animation不可用了，会返回nil
- (INSRecursiveAnimation * _Nullable) mapRecursiveAnimation:(INSRecursiveAnimation *)animation;

@end

NS_ASSUME_NONNULL_END
