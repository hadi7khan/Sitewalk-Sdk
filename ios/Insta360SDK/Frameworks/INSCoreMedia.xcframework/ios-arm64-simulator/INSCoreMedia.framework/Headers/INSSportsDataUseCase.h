//
//  INSSportsDataUseCase.h
//  INSCoreMedia
//
//  Created by huangzengtao on 2024/8/13.
//  Copyright © 2024 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#import "INSCoreMediaSDK.h"

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, INSSportsDataSourceType) {
    INSSportsDataSourceTypeFit = 0,
    INSSportsDataSourceTypeGpx = 1
};

typedef NS_ENUM(NSUInteger, INSSportsDataCovertError) {
    INSSportsDataCovertErrorSuccess = 0,

    // Error codes from fcptinyxml\fcptinyxml.h
    INSSportsDataCovertErrorXmlNoAttribute,
    INSSportsDataCovertErrorXmlWrongAttributeType,
    INSSportsDataCovertErrorXmlErrorFileNotFound,
    INSSportsDataCovertErrorXmlErrorFileCouldNotBeOpened,
    INSSportsDataCovertErrorXmlErrorFileReadError,
    INSSportsDataCovertErrorUnusedXmlErrorElementMismatch,
    INSSportsDataCovertErrorXmlErrorParsingElement,
    INSSportsDataCovertErrorXmlErrorParsingAttribute,
    INSSportsDataCovertErrorUnusedXmlErrorIdentifyingTag,
    INSSportsDataCovertErrorXmlErrorParsingText,
    INSSportsDataCovertErrorXmlErrorParsingCdata,
    INSSportsDataCovertErrorXmlErrorParsingComment,
    INSSportsDataCovertErrorXmlErrorParsingDeclaration,
    INSSportsDataCovertErrorXmlErrorParsingUnknown,
    INSSportsDataCovertErrorXmlErrorEmptyDocument,
    INSSportsDataCovertErrorXmlErrorMismatchedElement,
    INSSportsDataCovertErrorXmlErrorParsing,
    INSSportsDataCovertErrorXmlCannotConvertText,
    INSSportsDataCovertErrorXmlNoTextNode,
    INSSportsDataCovertErrorXmlElementDepthExceeded,

    // Common error codes
    INSSportsDataCovertErrorUnsupportedInputFile = 101,  // 不支持的输入文件，当前只支持后缀为.fit或.gpx的文件（大小写不敏感）
    INSSportsDataCovertErrorInputFileOpenError,
    INSSportsDataCovertErrorOutputFileOpenError,
    INSSportsDataCovertErrorInputFileDecodeError,
    INSSportsDataCovertErrorInputFileNullNode,
    INSSportsDataCovertErrorInputFileValueParseError,
    INSSportsDataCovertErrorInputFileStartTimeInSecondsParseError,  // 找不到StartTimeInSeconds相关字段或解析失败

    // Gpx only
    INSSportsDataCovertErrorGpxFileNoTrackButWayPointFound = 201,  // Gpx文件中没有trk节点，但有wpt（描述景点）
    INSSportsDataCovertErrorGpxFileNoTrackButRouteFound,  // Gpx文件中没有trk节点，但有rte（描述路线）
    INSSportsDataCovertErrorGpxFileNoTrackFound,  // Gpx文件中没有trk、trk、rte节点
};

@interface INSSportsDataUseCase : NSObject

/// 输入Fit路径，导出Csv
/// @param inputPath Fit路径
/// @param csvPath 导出Csv路径
- (INSSportsDataCovertError)toCsv:(NSString *)inputPath csvPath:(NSString *)csvPath;

/// 输入Fit/Gpx路径，导出业务关心的数据到Json文件
/// @param inputPath Fit路径
/// @param jsonPath 导出Json路径
- (INSSportsDataCovertError)toInsJson:(NSString *)inputPath jsonPath:(NSString *)jsonPath;

/// 输入Fit/Gpx buffer，导出业务关心的数据到Json文件
/// @param sourceType 来源类型
/// @param content 来源buffer
/// @param jsonPath 导出Json路径
- (INSSportsDataCovertError)contentToInsJson:(INSSportsDataSourceType)sourceType content:(NSString *)content jsonPath:(NSString *)jsonPath;

@end

NS_ASSUME_NONNULL_END
