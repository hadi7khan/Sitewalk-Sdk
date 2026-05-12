#import <Foundation/Foundation.h>
#import "INSProposalsBuffer.h"
#import "INSUniTransResult.h"
#import "INSAutoPanoCutFilter.h"
#import "INSTargetKeeper.h"
#import "INSSceneModelMap.h"
NS_ASSUME_NONNULL_BEGIN

/* bva中EditConfigs类的映射INSEditConfigs */
@interface INSAutoFrameMusicInterval: NSObject

// 单位是秒
@property (nonatomic, assign) float start;
@property (nonatomic, assign) float end;
@property (nonatomic, assign) int loopTimes;

- (instancetype)initWithStart:(float)start end:(float)end 
                    loopTimes:(int)loopTimes;

@end

@interface INSAutoFrameEditConfigs: NSObject

@property (nonatomic, readonly, copy) NSString *musicPath;
@property (nonatomic, readonly, nullable) INSAutoFrameMusicInterval *musicInterval;

- (instancetype)initWithMusicPath:(NSString *)musicPath 
                    musicInterval:(nullable INSAutoFrameMusicInterval *)musicInterval;

@end

/* bva中MusicTemplate类的映射INSMusicTemplate */
@interface INSAutoFrameMusicTemplate: NSObject

// 单位是秒
@property (nonatomic, assign) float start;
@property (nonatomic, assign) float end;
@property (nonatomic, assign) int loopTimes;

- (instancetype)initWithStart:(float)start
                          end:(float)end
                    loopTimes:(int)loopTimes;

@end

typedef NS_ENUM(NSInteger, INSShotPriority) {
    ShotNormal = 0,
    ShotMidHigh = 1,
    ShotHigh = 2,
    ShotStrong = 3,
};

@interface INSAutoFrameShot: NSObject

@property(nonatomic) float startTimeMs;
@property(nonatomic) float endTimeMs;
@property(nonatomic, readonly, nullable) INSUniTransResult *uni;
@property(nonatomic, readonly, copy) NSString* source_url;
@property(nonatomic, readonly) int targetId; // 底层的proposalId
@property(nonatomic, readonly) int filterId; // filter算法中使用的id
@property(nonatomic, readonly) int fineShotId; // 成片中用的使用的id
@property(nonatomic) float avgWeight;  //片段得分
@property(nonatomic, readonly, copy) NSString* filter_name;

// 是否为apei选段
@property(nonatomic) bool isApeiShot;  

- (nullable NSError*)setShotUniTrans:(INSUniTransResult *)uniTransResult;
- (nullable NSError*)setShotPriority:(INSShotPriority)priority;
- (nullable NSError*)setShotRenderDuration:(float)renderDuration;
- (float)getShotRenderDuration;
- (void)deleteUniTrans; // 删除运镜
/**
 * @brief 根据时间（ms）来trim shot
 *
 * @param insRes app保存的filter结果
 * @param startMs 输入，trim的起始时间
 * @param endMs 输入，trim的结束时间
 * @param trimTrans 输入，是否对运镜也做运镜，默认false
 * @return int 错误码，0（执行成功），其他（执行失败）
 */
- (nullable NSError*)trim:(INSAutoPanoCutFilterResKit *)insRes startMs:(float)startMs endMs:(float)endMs trimTrans:(BOOL)trimTrans setEdited:(BOOL)setEdited;

/**
 * @brief 获得shot的时间区间，返回值单位为ms
 *
 * @param startMs 输出，起始时间
 * @param endMs 输出，结束时间
 * @return int
 */
- (NSInteger)getTimeInterval:(float)startMs endMs:(float)endMs;

/**
 * @brief 将is_edited状态设置为True，表示已经编辑过运镜
 *
 */
- (void)setEdited;

/**
 * @brief 获取Shot是否被编辑的状态
 *
 * @return BOOL
 */
- (BOOL)getEditStatus;

/**
 * @brief 选中
 *
 */
- (void)pick;

/**
 * @brief 取消选中
 *
 */
- (void)unPick;

/**
 * @brief 获取选中状态
 *
 * @return BOOL
 */
- (BOOL)getPickStatus;

// 实时计算Proposals的平均权重。注意平均权重在Trim会变动，需要重新调用此接口获取实时数据。
- (float)calcAvgWeight;

@end

@interface INSAutoFrameMovie: NSObject

@property (nonatomic) NSArray<INSAutoFrameShot*>* fineShots;
@property (nonatomic) INSAutoFrameMusicTemplate* musicTemplate;

- (nullable INSAutoFrameShot*)findShot:(INSAutoPanoCutFilterResKit*)insRes filterId:(int)filterId; // 通过id找到shot，shot来源是成片movie res里面的shot
- (nullable NSError*)setMovieEditConfigs:(INSAutoFrameEditConfigs *)editConfigs; // 设置剪辑配置
- (nullable NSError*)setMovieUpdateDuration:(BOOL)updateDuration; // 设置是否更新所有shot的时长
- (nullable NSError*)setMovieIsFirstCut:(BOOL)isFirstCut; // 是否第一次输入剪辑
- (BOOL)getMovieUpdateDuration; // 查看是否更新了所有shot的时长
- (BOOL)getMovieIsFirstCut; // 查看是否第一次输入剪辑
- (NSArray<INSAutoPanoCutTarget*>*) getOriginTargets:(INSAutoPanoCutFilterResKit*)insRes fps:(double)fps;
- (nullable INSAutoPanoCutTarget*) getSpecificTargetById:(INSAutoPanoCutFilterResKit*)insRes targetId:(int)targetId fps:(double)fps;
- (nullable INSAutoFrameShot*)updateMovieShot:(INSAutoFrameShot*)insShot; // 每次对shot进行操作，比如trim了，要调用该方法将更新的shot
- (nullable NSError*)moveFineShots:(int)fromIndex toIndex:(int)toIndex;
- (void)setFilterRes:(INSAutoPanoCutFilterResKit*)insRes; // 给movie设置filterRes

@end

/* 给app操作自动剪辑的Manager对象 */
@interface INSAutoFrameManager: NSObject

- (instancetype)init;

- (nullable NSError*)createEditor:(NSString*)templateJsonDir isFixed:(bool)isFixed modelIDPathList:(nonnull NSArray<INSModelIDPath*>*) modelIDPathList;

- (nullable INSAutoFrameMovie*)montage:(bool)isFirstCut editConfig:(INSAutoFrameEditConfigs*)editConfig insRes:(INSAutoPanoCutFilterResKit *)insRes;

- (nullable INSAutoFrameMovie*)startMusicAutoFrameEdit:(INSAutoFrameMovie*)montageMovie strongBeat:(bool)strongBeat;

- (nullable INSAutoFrameShot*)insertFineShot:(INSAutoFrameMovie*)movie insertShot:(INSAutoFrameShot*)insertShot atIndex:(int)insertIndex; // 插入shot，这个shot来源是调用findShot获得的

- (nullable INSAutoFrameShot*)insertFineShotWithId:(INSAutoPanoCutFilterResKit*)insRes movie:(INSAutoFrameMovie*)movie filterId:(int)filterId atIndex:(int)insertIndex; // 通过filterid插入对应的shot，shot来源是成片movie res里面的shot

- (nullable NSError*)popMovieFineShot:(INSAutoFrameMovie*)movie fineShotId:(int)fineShotId; // 删除fine shot

// 获取filterRes里面的shots，<key是filter_id, value是shot>
- (NSArray<INSAutoFrameShot*>*)getRawShots:(INSAutoPanoCutFilterResKit*)insRes removeDuplicates:(bool)removeDuplicates;

// 取消操作
- (void)cancelAutoFrame;

// debug开关
- (void)setDebugOn:(bool)isDebugOn;

// 设置debug文件缓存目录
- (void)setDebugCacheDir:(NSString*)cacheDir;

@end

NS_ASSUME_NONNULL_END

