//
//  INSPreview3OptionKeyKit.h
//  INSCoreMedia
//
//  Created by ruiwen feng on 2022/6/28.
//  Copyright © 2022 insta360. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
/// output range
typedef NS_ENUM(NSInteger, INSPreviewer3OutputColorRange) {
    INSPreviewer3OutputColorRangeVideoRange = 0,
    INSPreviewer3OutputColorRangeFullRange  = 1,
    INSPreviewer3OutputColorRangeAuto = 2,
};

/// Play Clock Sync Mode
typedef NS_ENUM(NSInteger, INSPreviewer3PlayClockSyncMode) {
    INSPreviewer3PlayClockSyncModeVideo = 0,
    INSPreviewer3PlayClockSyncModeAudio  = 1,
};

typedef NSString *Previewer3OptionsKeyName;

/**
 * bool, optional, default true.
 * Set true will try open hwaccel decoding, false only use cpu decoding.
 */
extern Previewer3OptionsKeyName const kINSPreviewer3EnableVideoHwaccel;
/**
 * bool, optional, default false.
 * for Cuda Decoder, output pixfmt will change from AV_PIX_FMT_CUDA -> AV_PIX_FMT_NV12
 */
extern Previewer3OptionsKeyName const kINSPreviewer3CopyVideoHwaccel;
/**
 * int, optional. default 0.
 * Only work in cpu decoding.
 */
extern Previewer3OptionsKeyName const kINSPreviewer3DecodeThreads;
/**
 * int, gl version, should be 2 or 3, if not set, default 3
 */
extern Previewer3OptionsKeyName const kINSPreviewer3GlVersion;
/**
 * type: CodecOutputColorSpace, default: CodecOutputColorSpace::kAuto.
 * Only support by h264_videotoolboxasync decoder, other
 * decoder will ignore this option.
 */
extern Previewer3OptionsKeyName const kINSPreviewer3OutputColorRange;

// type: bool
// for factory app, use to diable left audio channel
extern Previewer3OptionsKeyName const kINSPreviewer3DisableLeftChannel;

// type: bool
// for factor app, use to disable right audio channel
extern Previewer3OptionsKeyName const kINSPreviewer3DisableRightChannel;

// type: int, milliseconds.
// default: 1000
// if you set to 0, then smooth switch caching will disabled
extern Previewer3OptionsKeyName const kINSPreviewer3SmoothSwitchCachingDurationMs;

// type: bool
// default: false
// enable buffering or not
extern Previewer3OptionsKeyName const kINSPreviewer3EnableBuffering;

// type: bool
// default: false
// enable buffering, and enable buffer progress status callback
// when the buffer is not enough, stop rendering and wait for the buffer to fill
extern Previewer3OptionsKeyName const kINSPreviewer3EnableBufferingProgress;

// type: bool
// default: false
// ImageClipReader automatically scales the image on the mobile by default, set true to disable.
extern Previewer3OptionsKeyName const kINSPreviewer3DisableImageAutoScale;

// type: int64_t
// default: -2147483648L = INT_MIN
// for android, set internal network id, affect ffmpeg/curl/httplib.
// Note:
//   1. This id will override global network id
//   2. Set -1 to ignore global network id.
extern Previewer3OptionsKeyName const kINSPreviewer3NetworkId;

// type: bool
// default: false
// true to enable spatial audio filter for 3d audio.
extern Previewer3OptionsKeyName const kINSPreviewer3EnableSpatialAudio;

// type: int64_t
// default: -2147483648L = INT_MIN
// for android, set internal network id, affect ffmpeg/curl/httplib.
// Note:
//   1. This id will override global network id
//   2. Set -1 to ignore global network id.
//   3. for android, this is used for bgm source
extern Previewer3OptionsKeyName const kINSPreviewer3BgmNetworkId;

// type: int
// default: 2
// 0 no bf, 1 soft, 2 strong bf
// used to test beamform level
extern Previewer3OptionsKeyName const kINSPreviewer3AudioBeamformLevel;
// type: bool
// default: false
// current only work on iOS or android
// true to enable share decoder.
extern Previewer3OptionsKeyName const kINSPreviewer3EnableShareDecoderInJumpcut;

// type: bool
// default: false
// true to disable clip front cache.
// this may cause player unsmooth.
extern Previewer3OptionsKeyName const kINSPreviewer3DisableClipCache;

/*
 * bool, default false.
 * Only software or hevc_videotoolboxasync decoder support.
 * true to force decoder output nv12 when decoding 10bit video.
 */
extern Previewer3OptionsKeyName const kINSPreviewer3Force10bitVideoOutputNV12;

/*
* bool, default false
* disable format parse cache in previewer.
* only affect http file.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3DisableFormatParseCache;

/*
* bool, default false
* disable back cache in packet cache.
* only affect http file.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3DisableBackCacheInPktSrc;

/*
* bool, default false, test only.
* disable background decoder, used to test cutscenes cache on desktop
*/
extern Previewer3OptionsKeyName const kINSPreviewer3DisableBackgroundDecode57K;

/*
* bool, default true.
* we output optional seek frame first, than output main file seek frame.
* set false to disable output optional seek frame first.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3OutputOptionalSeekFrameFirst;

/*
* type INSPreviewer3PlayClockSyncMode
* only support INSPreviewer3PlayClockSyncModeVideo and INSPreviewer3PlayClockSyncModeAudio
*/
extern Previewer3OptionsKeyName const kINSPreviewer3PlayClockSyncMode;
/*
* type bool, default false.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3PreferBGMAndAllowDropOriginal;

// type: int, default: 85, range [0, 100]
// the buffering progress threhold value, used to determine buffer enougth or not
extern Previewer3OptionsKeyName const kINSPreviewer3BufferingProgressThreshold;

// type: int, default 300
// the min duration of cutscenes cache in milliseconds, must large than default.
// for http url, cost of load first sample may large than 300ms.
extern Previewer3OptionsKeyName const kINSPreviewer3MinCutscenesCacheDurationMs;

/*
* int, default 0, means determined by bmg
* ios only, do not set this value to a too large value!
*/
extern Previewer3OptionsKeyName const kINSPreviewer3FileClipReaderQueueSize;


/*
* bool, default false
* set true to use optional file while jumpcut/project clip switch for http.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3ForceOptionalTransitionForHttp;

/**
* bool, default false
* allow break NextSampleToSample advance while seeking.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3EnableInaccurateSeeking;

/**
* bool, default false. only valid with SyncMode::AUDIO
* enable drop video packet by audio clock.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3EnableDropVideoPacket;

/**
* bool, default true. fake BGM audio clock.
* In the remote camera or card reader environment,
* video playback at high speed is limited by IO rate.
* Setting it to true makes BGM playback unaffected by video
* Note:
* 1. BGM will use an independent fake clock to continue playing until the end of the video
* 2. Video will not drop frames, so video progress will not align with BGM
* 3. The original sound is muted in the timescaled range.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3EnableFakeBGMClock;


/**
* double, default 0.125, means 8X speed
* audio will be muted in timescale which the factor less it or keyframeonly=true.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3MuteOriginalAudioForScaleFactorLessThan;

/** type: double, value range(0, 1.0)
 * specify cs cache mjpeg down-sampling factor
 * see CutscenesEncoder::GetEncodeSize for detail
*/
extern Previewer3OptionsKeyName const kINSPreviewer3CutscenesCacheDownSamplingFactor;

/** type: int, default 0
 * , if set to 560, means set cs cache mjpeg down-sampling the minimum length of the short edge to 560.
 * if the short edge after down-sampling is less than DownSamplingMinLength, use DownSamplingMinLength.
 * specify cs cache mjpeg down-sampling factor
 * see CutscenesEncoder::GetEncodeSize for detail
*/
extern Previewer3OptionsKeyName const kINSPreviewer3CutscenesCacheDownSamplingMinLength;

/** type: int
 * default: 300 (MBytes)
 * ImageClipReader will cache few samples instead of all samples from now on
 * this key determines how many image samples can be cached in memory.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3ImageClipReaderPoolSize;

/**
* bool, default false. if editing in lrv preview mode, previewer
* will delay preparing caches progress until switching to vid preview mode.
*/
extern Previewer3OptionsKeyName const kINSPreviewer3DelayPrepareCacheForOptionalEditing;
/**
*double 用来修改预览解码帧的分辨率. 设置后帧的分辨率会乘上这个系数
*/
extern Previewer3OptionsKeyName const kINSPreviewer3VideoOutputScaleFactor;


NS_ASSUME_NONNULL_END
