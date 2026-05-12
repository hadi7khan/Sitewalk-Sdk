//
//  INSFrameListener.h
//  INSMediaApp
//
//  Created by pengwx on 17/2/20.
//  Copyright © 2017年 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

@interface INSFrameListener : NSObject

- (BOOL) frameStart;

- (BOOL) frameStop;

@end
