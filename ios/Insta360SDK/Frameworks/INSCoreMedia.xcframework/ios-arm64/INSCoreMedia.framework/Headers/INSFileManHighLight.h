//
//  FileManHighLight.h
//  INSCoreMedia
//
//  Created by tianbao wang on 2025/3/26.
//  Copyright © 2025 insta360. All rights reserved.
//

#ifndef FileManHighLight_h
#define FileManHighLight_h
#import "INSFileMan.h"

@interface INSFileManHighLight : INSFileMan

-(instancetype) initWithTag:(NSString *)tag
                start:(int)start
                end:(int)end
                      error:(NSError **)error;

-(instancetype) initWithTag:(NSString *)tag
                      error:(NSError **)error;

-(NSString *) apeiOutputFile:(NSError **)error;
-(NSString *) editorOutputFile:(NSError **)error;
-(NSString *) forwardOutputFile:(NSError **)error;

@end

#endif /* FileManHighLight_h */
