#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, INSClipExportType) {
    ClipExportTypeOther = 0,   // 其他的导出类型不关心
    ClipExportTypePanoToPlane = 1, // 全景导平面
    ClipExportTypePlaneToPlane = 2, // 平面导平面
    ClipExportTypeImageToPlane = 3,  // 图片导平面
};

@interface INSExportPerformanceData : NSObject

- (instancetype)init;

@property (atomic, assign) double maxTimeMs;
@property (atomic, assign) double minTimeMs;
@property (atomic, assign) double meanTimeMs;
@property (atomic, assign) int frameCount;
@property (atomic, assign) double variance;
@property (nonatomic, copy) NSString* name;

@end

@interface INSTotalExportVideoData : NSObject

@property (nonatomic, copy) NSString* exportResolution; // 导出视频分辨率
@property (nonatomic, assign) bool onDolby; // 导出视频是否开启杜比
@property (nonatomic, assign) bool onDenoise; // 导出视频是否开启降噪
@property (nonatomic, assign) bool onColorPlus; // 导出视频是否开启颜色增强
@property (nonatomic, assign) double exportBitRate; // 导出视频的比特率

@end

@interface INSSingleExportClipData : NSObject

@property (nonatomic, copy) NSString* clipSource; // 该clip的素材来源url
@property (nonatomic, copy) NSString* clipCameraType; // 该clip的素材来源url
@property (nonatomic, assign) double clipDurationMs; // 该clip的时长
@property (nonatomic, copy) NSString* srcResolution; // 该clip原素材分辨率
@property (nonatomic, assign) double clipCostTimeMs; // 该clip处理的时长
@property (nonatomic, assign) float clipDefingeRate; // 该clip去紫边的占比
@property (nonatomic, assign) INSClipExportType clipExportType; // 该clip处理的时长

@end

@interface INSExporterClipAlgoInfo : NSObject
@property (nonatomic, assign) int  clipIndex;
@property (nonatomic, assign) BOOL enableAe;
@property (nonatomic, assign) BOOL enableBlockDenoise;
@property (nonatomic, assign) BOOL enableDefringe;
@property (nonatomic, assign) BOOL enablePostSharpen;
@property (nonatomic, assign) BOOL enableBeforeRenderFrameInsert;
@property (nonatomic, assign) BOOL enableAfterRenderFrameInsert;
@end
