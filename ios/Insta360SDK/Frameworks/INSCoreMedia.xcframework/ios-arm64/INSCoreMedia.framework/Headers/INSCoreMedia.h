//
//  INSCoreMedia.h
//  INSCoreMedia
//
//  Created by pengwx on 16/12/21.
//  Copyright © 2016年 insta360. All rights reserved.
//

#import <UIKit/UIKit.h>

//! Project version number for INSCoreMedia.
FOUNDATION_EXPORT double INSCoreMediaVersionNumber;

//! Project version string for INSCoreMedia.
FOUNDATION_EXPORT const unsigned char INSCoreMediaVersionString[];

// In this header, you should import all the public headers of your framework using statements like #import <INSCoreMedia/PublicHeader.h>


//fundation
#import <INSCoreMedia/INSCoreMediaSDK.h>
#import <INSCoreMedia/INSPlayerProtocol.h>
#import <INSCoreMedia/INSPlayerImage.h>
#import <INSCoreMedia/INSAudioSample.h>
#import <INSCoreMedia/INSRecordProtocol.h>
#import <INSCoreMedia/INSSuperRecordWriter.h>

#import <INSCoreMedia/UIImage+INSMediaSDK.h>
#import <INSCoreMedia/NSData+AES256.h>

#import <INSCoreMedia/INSMediaGyro.h>
#import <INSCoreMedia/INSMediaGyro+Feature.h>
#import <INSCoreMedia/INSMediaGps.h>
#import <INSCoreMedia/INSMediaFocus.h>
#import <INSCoreMedia/INSMediaOrientation.h>
#import <INSCoreMedia/INSMediaEuler.h>
#import <INSCoreMedia/INSMotionData.h>
#import <INSCoreMedia/INSMediaCropWindow.h>
#import <INSCoreMedia/INSMediaAAA.h>
#import <INSCoreMedia/INSTimeMap.h>
#import <INSCoreMedia/INSTimeMap+data.h>
#import <INSCoreMedia/INSImageFusion.h>
#import <INSCoreMedia/INSSceneModelMap.h>
#import <INSCoreMedia/INSMediaGyroRoll.h>
#import <INSCoreMedia/INSAnimationTool.h>


//multi view
#import <INSCoreMedia/INSMultiViewInfo.h>
#import <INSCoreMedia/INSMultiViewCell.h>
#import <INSCoreMedia/INSMultiViewCircleCell.h>
#import <INSCoreMedia/INSMultiviewConfiguration.h>
#import <INSCoreMedia/INSMultiviewScheme.h>
#import <INSCoreMedia/INSMultiviewDisplay.h>
#import <INSCoreMedia/INSMultiviewDisplayManager.h>

//util
#import <INSCoreMedia/INSMetadata.h>
#import <INSCoreMedia/INSLogo.h>
#import <INSCoreMedia/INSWatermark.h>
#import <INSCoreMedia/INSImageExif.h>
#import <INSCoreMedia/INSImageXmp.h>
#import <INSCoreMedia/INSTrim.h>
#import <INSCoreMedia/INSPlayRateRange.h>
#import <INSCoreMedia/INSImageMetadataProcessor.h>
#import <INSCoreMedia/INSSingleHDRInfo.h>
#import <INSCoreMedia/INSCoordinateScale.h>
#import <INSCoreMedia/INSTimeRange.h>
#import <INSCoreMedia/INSMediaPos.h>
#import <INSCoreMedia/insFloat.h>
#import <INSCoreMedia/INSStitchingInfo.h>
#import <INSCoreMedia/INSSkyMirrorCacheManager.h>
#import <INSCoreMedia/INSExporterLog.h>
#import <INSCoreMedia/INSExporterLogInfo.h>
#import <INSCoreMedia/INSExporterLogJson.h>
#import <INSCoreMedia/INSVideoTagger.h>
#import <INSCoreMedia/INSImageTags.h>
#import <INSCoreMedia/INSStandMotionHeadTracker.h>
#import <INSCoreMedia/INSFpsSelectFilter.h>
#import <INSCoreMedia/INSFileDownloader.h>
#import <INSCoreMedia/INSFramePtsPlayer.h>
#import <INSCoreMedia/INSFrameListener.h>
#import <INSCoreMedia/LowPerformantDeviceHandler.h>
#import <INSCoreMedia/INSMetalVisionStabFilter.h>
#import <INSCoreMedia/INSVisionStabGenerator.h>
#import <INSCoreMedia/INSCameraAnimation.h>
#import <INSCoreMedia/INSCommitChecker.h>
#import <INSCoreMedia/INSNumberPlateDetect.h>
#import <INSCoreMedia/INSAnimationTool2.h>
#import <INSCoreMedia/DenoiseTableEncryptor.h>
#import <INSCoreMedia/INSDiskCacheSetting.h>

//render
#import <INSCoreMedia/INSLens.h>
#import <INSCoreMedia/INSLens+Feature.h>
#import <INSCoreMedia/INSLensOffset.h>
#import <INSCoreMedia/INSLensOffset+Feature.h>
#import <INSCoreMedia/INSOffsetCalculator.h>
#import <INSCoreMedia/INSOffsetParser.h>
#import <INSCoreMedia/INSTailClear.h>

#import <INSCoreMedia/INS3DObject.h>
#import <INSCoreMedia/INSCamera.h>
#import <INSCoreMedia/INSRenderManager.h>
#import <INSCoreMedia/INSDisplayLink.h>

#import <INSCoreMedia/INSRenderProtocol.h>
#import <INSCoreMedia/INSRenderType.h>
#import <INSCoreMedia/INSRender.h>
#import <INSCoreMedia/INSDuplicateRender.h>
#import <INSCoreMedia/INSDoubleAsteroidRender.h>
#import <INSCoreMedia/INSFaceOffRender.h>

#import <INSCoreMedia/INSFlatPanoRender.h>
#import <INSCoreMedia/INSPreviewRender.h>
#import <INSCoreMedia/INSSphericalPanoRender.h>
#import <INSCoreMedia/INSSphericalParallaxRender.h>
#import <INSCoreMedia/INSSphericalRender.h>
#import <INSCoreMedia/INSParallaxPanoRender.h>
#import <INSCoreMedia/INSNormalRender.h>
#import <INSCoreMedia/INSMultiviewRender.h>
#import <INSCoreMedia/INSMultiviewPanoRender.h>
#import <INSCoreMedia/INSMultiviewFlatRender.h>
#import <INSCoreMedia/INS120FPSThumbnailRender.h>
#import <INSCoreMedia/INSRender+GestureRecognizer.h>
#import <INSCoreMedia/INSFlatGyroAdjustRender.h>
#import <INSCoreMedia/INSTransformRender.h>
#import <INSCoreMedia/INSVR180FlatPanoRender.h>
#import <INSCoreMedia/INSVR180SphericalPanoRender.h>
#import <INSCoreMedia/INSGiantAsteroidRender.h>
#import <INSCoreMedia/INSMultiScreenRender.h>
#import <INSCoreMedia/INSSkyMirrorRender.h>
#import <INSCoreMedia/INSSuperRecordRender.h>
#import <INSCoreMedia/INSSkySegRender.h>
#import <INSCoreMedia/INSRoboticArmRender.h>
#import <INSCoreMedia/INSFlatPanoPreviewRender.h>
#import <INSCoreMedia/INSRenderStateRes.h>

//offscreen render
#import <INSCoreMedia/INSOffscreenRender.h>
#import <INSCoreMedia/INSMultiviewPanoOffscreenRender.h>
#import <INSCoreMedia/INSMultiviewFlatOffscreenRender.h>
#import <INSCoreMedia/INSFlatPanoOffscreenRender.h>
#import <INSCoreMedia/INSFlatGyroAdjustOffscreenRender.h>
#import <INSCoreMedia/INSSphericalFlatOffscreenRender.h>
#import <INSCoreMedia/INSSphericalPanoOffscreenRender.h>
#import <INSCoreMedia/INSNormalOffscreenRender.h>
#import <INSCoreMedia/INSTransformOffscreenRender.h>
#import <INSCoreMedia/INSVR180FlatPanoOffscreenRender.h>
#import <INSCoreMedia/INSVR180SphericalPanoOffscreenRender.h>
#import <INSCoreMedia/INSWidePanoOffscreenRender.h>
#import <INSCoreMedia/INSDoubleAsteroidOffscreenRender.h>
#import <INSCoreMedia/INSFaceOffOffscreenRender.h>
#import <INSCoreMedia/INSGiantAsteroidOffscreenRender.h>
#import <INSCoreMedia/INSMultiScreenOffscreenRender.h>
#import <INSCoreMedia/INSSkyMirrorOffscreenRender.h>
#import <INSCoreMedia/INSRoboticArmOffScreenRender.h>
#import <INSCoreMedia/INSSkySegOffScreenRender.h>

//filter
#import <INSCoreMedia/INSFilterType.h>
#import <INSCoreMedia/INSFilter.h>
#import <INSCoreMedia/INSFilter+type.h>
//#import <INSCoreMedia/INSSharpenFilter.h>
#import <INSCoreMedia/INS3DLutFilter.h>
#import <INSCoreMedia/INSFilterHelper.h>
#import <INSCoreMedia/INSFilterInfo.h>
#import <INSCoreMedia/INSAeFilterCloudData.h>

#import <INSCoreMedia/INSProjectionStrategy.h>
#import <INSCoreMedia/INSProjectionInfo.h>
#import <INSCoreMedia/INSProjectionParam.h>
#import <INSCoreMedia/INSProjectionInfoOffset.h>
#import <INSCoreMedia/INSEyePoint.h>
#import <INSCoreMedia/INSVisionField.h>
#import <INSCoreMedia/INSRenderView.h>
#import <INSCoreMedia/INSRenderView+Mask.h>
//#import <INSCoreMedia/INSRenderView+FaceTrack.h>
#import <INSCoreMedia/INSRenderView+BulletTime.h>
#import <INSCoreMedia/INSRender+Mask.h>
#import <INSCoreMedia/INSMask.h>
#import <INSCoreMedia/INSFlatMask.h>
#import <INSCoreMedia/INSMaskInfo.h>
#import <INSCoreMedia/INSMaskRes.h>
//#import <INSCoreMedia/INSFaceSDK.h>
#import <INSCoreMedia/INSInfo.h>
#import <INSCoreMedia/INSMapInfo.h>
//record
#import <INSCoreMedia/INSDeepTrackerInfo.h>
#import <INSCoreMedia/INSScreenRecorder.h>
#import <INSCoreMedia/INSGamePlayRecorder.h>
#import <INSCoreMedia/INSScreenRecorderBuilder.h>
#import <INSCoreMedia/INSScreenTracker.h>
#import <INSCoreMedia/INSScreenTrackerRecorderDelegate.h>
#import <INSCoreMedia/INSBgm.h>
#import <INSCoreMedia/INSTemplateRecorder.h>
#import <INSCoreMedia/INSDirectionRecorder.h>
#import <INSCoreMedia/INSBigboomRecorder.h>
#import <INSCoreMedia/INSLeadRoleRecorder.h>
#import <INSCoreMedia/INSSaliencyRecorder.h>
#import <INSCoreMedia/INSTransitionRecorder.h>
#import <INSCoreMedia/INSPanoTransPlusAnimationParam.h>
#import <INSCoreMedia/INSRealtimeRecorder.h>
#import <INSCoreMedia/INSTrackerRecorder.h>
#import <INSCoreMedia/INSDoubleAsteroidRecorder.h>
#import <INSCoreMedia/INSTimeshift2Recorder.h>
#import <INSCoreMedia/INSScreenRecorderModel.h>
#import <INSCoreMedia/INSHeroFollowTracker.h>
#import <INSCoreMedia/INSDualHeroFollowTracker.h>
#import <INSCoreMedia/INSHeroFollowRecorder.h>
#import <INSCoreMedia/INSOneTakeRecorder.h>
#import <INSCoreMedia/INSPassByRecorder.h>
#import <INSCoreMedia/INSAnimationRecorder.h>
#import <INSCoreMedia/INSEulerModel.h>

//detect & processor & AI tracker
#import <INSCoreMedia/INSDeepLearningMeasure.h>
#import <INSCoreMedia/INSTrackerSequence.h>
#import <INSCoreMedia/INSTrackerSeqDistributor.h>
#import <INSCoreMedia/INSROIDetector.h>
#import <INSCoreMedia/INSDirectionProcessor.h>
#import <INSCoreMedia/INSMultiTargetTracker.h>
#import <INSCoreMedia/INSLeadRoleTracker.h>
#import <INSCoreMedia/INSDirectionTracker.h>
#import <INSCoreMedia/INSOrientationPlayer.h>
#import <INSCoreMedia/INSSaliencyTracker.h>
#import <INSCoreMedia/INSSkeletonTracker.h>
#import <INSCoreMedia/INSMoveSceneTracker.h>
#import <INSCoreMedia/INSClassifierTracker.h>
#import <INSCoreMedia/INSSkeletonRecommender.h>
#import <INSCoreMedia/INSSkeletonMultipleRecommender.h>
#import <INSCoreMedia/INSSkeletonFrameExporter.h>
#import <INSCoreMedia/INSSkeletonConfiguration.h>
#import <INSCoreMedia/INSStillRegionTracker.h>
#import <INSCoreMedia/INSPanoDetector.h>
#import <INSCoreMedia/INSMultiTargetPlusHero.h>

//previewer2
#import <INSCoreMedia/INSClip.h>
#import <INSCoreMedia/INSEmptyClip.h>
#import <INSCoreMedia/INSFileClip.h>
#import <INSCoreMedia/INSBgmClip.h>
#import <INSCoreMedia/INSImageClip.h>
#import <INSCoreMedia/INSDataSources.h>
#import <INSCoreMedia/INSPreviewer2.h>
#import <INSCoreMedia/INSTimeScale.h>
#import <INSCoreMedia/INSTimeScale+Extension.h>
#import <INSCoreMedia/INSTimeScaleUtil.h>
#import <INSCoreMedia/INSTimeMapUtils.h>
#import <INSCoreMedia/INSFileClipPos.h>
#import <INSCoreMedia/INSPreviewer2Pos.h>
#import <INSCoreMedia/INSEmSegment.h>
#import <INSCoreMedia/INSEmSegmentUtils.h>
#import <INSCoreMedia/INSClipConfig.h>
#import <INSCoreMedia/INSIntervalFramePlayer.h>
#import <INSCoreMedia/INSBgmSource.h>
#import <INSCoreMedia/INSPreviewerTimeMapper.h>

#import <INSCoreMedia/INSPreviewer3.h>
#import <INSCoreMedia/INSPlayBackTracking.h>
#import <INSCoreMedia/INSPreviewer3Pos.h>
#import <INSCoreMedia/INSPreview3OptionKeyKit.h>
#import <INSCoreMedia/INSDecoderInfo.h>
#import <INSCoreMedia/INSStitcherCacheGenerator.h>
//animation
#import <INSCoreMedia/INSAnimation.h>
#import <INSCoreMedia/INSAnimationState.h>
#import <INSCoreMedia/INSAsteroidAnimation.h>
#import <INSCoreMedia/INSDailyDisplayAnimation.h>
#import <INSCoreMedia/INSDailyDisplayListenerReq.h>
#import <INSCoreMedia/INSAutoFindAnimation.h>
#import <INSCoreMedia/INSAutoFindAnimationReq.h>

//gyro
#import <INSCoreMedia/INSGyroType.h>
#import <INSCoreMedia/INSGyroDataSource.h>
#import <INSCoreMedia/INSiPhoneGyroDataSource.h>
#import <INSCoreMedia/INSLiteGyroDataSource.h>
#import <INSCoreMedia/INSGyroRecorder.h>
#import <INSCoreMedia/INSGyroPBPlayer.h>
#import <INSCoreMedia/INSGyroPlayer.h>
#import <INSCoreMedia/INSGyroRealtimePlayer.h>
#import <INSCoreMedia/INSGyroFileWriter.h>
#import <INSCoreMedia/INSGyroFilePlayer.h>
#import <INSCoreMedia/INSExposureRecorder.h>
#import <INSCoreMedia/INSGyroPlayerWrapData.h>
#import <INSCoreMedia/INSExtraGyroDataGroup.h>

// gyro extension
#import <INSCoreMedia/INSGyroPBPlayer+Detector.h>
#import <INSCoreMedia/INSGyroPBPlayer+Image.h>
#import <INSCoreMedia/INSGyroPBPlayer+Tools.h>
#import <INSCoreMedia/INSBulletTimeMotion.h>
#import <INSCoreMedia/INSBulletTimePeriod.h>
#import <INSCoreMedia/INSCameraFlipMotion.h>
#import <INSCoreMedia/INSGaitStateMotion.h>


// iphone info
#import <INSCoreMedia/INSiPhoneExtraInfo.h>
#import <INSCoreMedia/INSiPhoneExposureData.h>
#import <INSCoreMedia/INSiPhoneGyroData.h>
#import <INSCoreMedia/INSiPhoneMetaData.h>
#import <INSCoreMedia/INSiPhoneMapTimeData.h>
#import <INSCoreMedia/INSiPhoneFrameInfoData.h>
#import <INSCoreMedia/INSiPhoneTrackInfoData.h>
#import <INSCoreMedia/INSiPhoneExtraInfoRead.h>
#import <INSCoreMedia/INSiPhoneExtraInfoWrite.h>

//#import <INSCoreMedia/version.h>
#import <INSCoreMedia/INSExtraInfo.h>
#import <INSCoreMedia/INSExtraInfo+Serializer.h>
#import <INSCoreMedia/INSExtraMetadata.h>
#import <INSCoreMedia/INSExtraMetadata+Serializer.h>
#import <INSCoreMedia/INSExtraGyroData.h>
#import <INSCoreMedia/INSExtraGyroData+Serializer.h>
#import <INSCoreMedia/INSMediaGyro+ExtraInfo.h>
#import <INSCoreMedia/INSMediaGps+ExtraInfo.h>
#import <INSCoreMedia/INSExtraGPSData.h>
#import <INSCoreMedia/INSExtraInfo+GyroDataOverflow.h>
#import <INSCoreMedia/INSExtraInfoTrim.h>
#import <INSCoreMedia/INSTailClipInfo.h>
#import <INSCoreMedia/INSExtraAAAData.h>
#import <INSCoreMedia/INSExtraHighlightData.h>
#import <INSCoreMedia/INSMediaHighlight.h>
#import <INSCoreMedia/INSHighlightPlayer.h>
#import <INSCoreMedia/INSMediaHighlight+Orientation.h>
#import <INSCoreMedia/INSMediaHighlight+Orientation2.h>
#import <INSCoreMedia/INSExtraInfoEmuTool.h>
#import <INSCoreMedia/INSExtraTimeMapperData.h>
#import <INSCoreMedia/INSMediaSpeed.h>
#import <INSCoreMedia/INSExtraSpeedData.h>
#import <INSCoreMedia/INSExtraTboxData.h>
#import <INSCoreMedia/INSMediaTbox.h>
#import <INSCoreMedia/INSDemuxerInfo.h>
#import <INSCoreMedia/INSExtraEditorData.h>
#import <INSCoreMedia/INSExtraFrameTypeVehicleInfoData.h>
#import <INSCoreMedia/INSMediaVehicle.h>
//muxer
#import <INSCoreMedia/INSMuxer.h>
#import <INSCoreMedia/INSH264Muxer.h>
#import <INSCoreMedia/INSPixelMuxer.h>
#import <INSCoreMedia/INSLiveMuxer.h>
#import <INSCoreMedia/INSPixelBufferMuxer.h>

//media
#import <INSCoreMedia/INSPlayer.h>
#import <INSCoreMedia/INSAVPlayer.h>
#import <INSCoreMedia/INSARPlayer.h>
#import <INSCoreMedia/INSTranscodeExporter.h>

//exporter
#import <INSCoreMedia/INSExporterDataBase.h>
#import <INSCoreMedia/INSRational.h>
#import <INSCoreMedia/INSExporterInfo.h>
#import <INSCoreMedia/INSExporterManager.h>
#import <INSCoreMedia/INSExporter.h>
#import <INSCoreMedia/INSTrimExporter.h>
#import <INSCoreMedia/INSRenderExporter.h>
#import <INSCoreMedia/INSFixFrameExporter.h>
#import <INSCoreMedia/INSProjectExporter.h>
#import <INSCoreMedia/INSVideoTranscoder.h>
#import <INSCoreMedia/INSSequenceExporter.h>
#import <INSCoreMedia/INSSequentialExporter.h>
#import <INSCoreMedia/INSAudioSplitExporter.h>

//exporter2
#import <INSCoreMedia/INSExporter2Info.h>
#import <INSCoreMedia/INSExporter2Source.h>
#import <INSCoreMedia/INSExporter2Audio.h>
#import <INSCoreMedia/INSExporter2Video.h>
#import <INSCoreMedia/INSExporter2Manager.h>
#import <INSCoreMedia/INSExportPerformanceData.h>
#import <INSCoreMedia/INSExporter2Session.h>
#import <INSCoreMedia/INSRenderExporter2Session.h>
#import <INSCoreMedia/INSMetalExporter2Session.h>
#import <INSCoreMedia/INSExportPerformanceData.h>
#import <INSCoreMedia/INSExportSimplify.h>
#import <INSCoreMedia/INSExportImageSimplify.h>

//auto editor
#import <INSCoreMedia/INSSceneFrameAnalyzer.h>
#import <INSCoreMedia/INSAutoEditRecommender.h>
#import <INSCoreMedia/INSAutoEditorConfigurations.h>
#import <INSCoreMedia/INSAutoEditorUtils.h>
#import <INSCoreMedia/INSAudioExtractor.h>

#import <INSCoreMedia/INSDeepAutoEditorLongAnalyzer.h>
#import <INSCoreMedia/INSDeepAutoEditorLongWrapData.h>
#import <INSCoreMedia/INSDeepAutoEditorAnalyzer.h>
#import <INSCoreMedia/INSDeepAutoEditorWrapData.h>
#import <INSCoreMedia/INSAutoBgmAnalyzeEncapsulation.h>
#import <INSCoreMedia/INSDeepAutoBgmAnalyzer.h>
#import <INSCoreMedia/INSDeepAutoBgmWrapData.h>

#import <INSCoreMedia/INSAutoEditorPanoGenerator.h>
#import <INSCoreMedia/INSAutoEditorPanoAnimation.h>
#import <INSCoreMedia/INSAutoEditorPanoWrapData.h>
#import <INSCoreMedia/INSAutoEditorPanoProcessor.h>
#import <INSCoreMedia/INSAutoEditorPanoRecorder.h>
#import <INSCoreMedia/INSWaveBeatAlgo.h>
#import <INSCoreMedia/INSSegmMergeExporter.h>
#import <INSCoreMedia/INSBasketBallCameraMovementGenerator.h>

// auto editor 3.0
#import <INSCoreMedia/INSAutoEditorV3.h>
#import <INSCoreMedia/INSAutoClipV3Backend.h>
#import <INSCoreMedia/INSAutoEditorV3Cluster.h>
#import <INSCoreMedia/INSOfflineVisResult.h>

#import <INSCoreMedia/INSProposalsBuffer.h>
#import <INSCoreMedia/INSTargetKeeper.h>
#import <INSCoreMedia/INSAutoPanoCutFrontEnd.h>

// timeshift in machine
#import <INSCoreMedia/INSAutoTimeshiftBackEnd.h>

// pano cut 1.0
#import <INSCoreMedia/INSAutoPanoCutBackend.h>
#import <INSCoreMedia/INSAutoPanoCutFront.h>
#import <INSCoreMedia/INSAutoForwardDirect.h>
#import <INSCoreMedia/INSAutoEidtorPanoProcessor2.h>
#import <INSCoreMedia/INSAutoPanoCutTotalFrontAnalyze.h>

//face detect, egg, beauty
//#import <INSCoreMedia/INSEGGAlgorithmInfo.h>
//#import <INSCoreMedia/INSFaceppAlgorithmInfo.h>
//#import <INSCoreMedia/INSFaceAlgorithmVerify.h>
#import <INSCoreMedia/INSFaceBeautyFilter.h>
#import <INSCoreMedia/INSFaceBeautyParam.h>
#import <INSCoreMedia/INSNvFilter.h>
#import <INSCoreMedia/NvsVideoEffect+Custom.h>
#import <INSCoreMedia/NvsEffect+Custom.h>
#import <INSCoreMedia/INSBELicenseHelper.h>
#import <INSCoreMedia/INSMetalNativeBytedFilter.h>

#import <INSCoreMedia/INSFaceInfo.h>
#import <INSCoreMedia/INSFaceDetectEngineConfig.h>

//parser
#import <INSCoreMedia/INSImageInfoParser.h>
#import <INSCoreMedia/INSVideoInfoParser.h>
#import <INSCoreMedia/INSAudioInfoParser.h>
#import <INSCoreMedia/INSExtraInfoParser.h>
#import <INSCoreMedia/INSVideoFrameExtracter.h>
#import <INSCoreMedia/INSHTTPSystemProxyBlackList.h>
#import <INSCoreMedia/INSTransitionParser.h>
#import <INSCoreMedia/INSTrackSequenceParser.h>
#import <INSCoreMedia/INSDemuxerInfoParser.h>
#import <INSCoreMedia/INSVideoInfoParser+Compatible.h>
#import <INSCoreMedia/INSAudioConverter.h>

// multiTile
#import <INSCoreMedia/INSCplDeserializer.h>
#import <INSCoreMedia/INSMultiTileExportProtocol.h>
#import <INSCoreMedia/INSCubemapConfig.h>

//tools
#import <INSCoreMedia/INSMediaTool.h>
#import <INSCoreMedia/INSSingleLensCalculator.h>
#import <INSCoreMedia/INSLiteDetector.h>
#import <INSCoreMedia/INSLLog.h>
#import <INSCoreMedia/INSIDRFrameDecoder.h>
#import <INSCoreMedia/INSViewOrientation.h>
#import <INSCoreMedia/INSVideoTimePicker.h>
#import <INSCoreMedia/INSFrameTimePicker.h>
#import <INSCoreMedia/INSVideoEndCutTime.h>
#import <INSCoreMedia/INSOpencvException.h>
#import <INSCoreMedia/INSNativeLibException.h>
#import <INSCoreMedia/INSHttpCacheProxy.h>
#import <INSCoreMedia/INSDemuxerCacheProxy.h>
#import <INSCoreMedia/INSAudioWaveform.h>
#import <INSCoreMedia/INSThumbNailParser.h>
#import <INSCoreMedia/INSRegisterLogCallback.h>
#import <INSCoreMedia/INSSoundKey.h>
#import <INSCoreMedia/INSImuSectionGenerator.h>
#import <INSCoremedia/INSShellRecDataParser.h>
#import <INSCoreMedia/INSLivePhotoTool.h>
#import <INSCoremedia/INSAudioDelayDetector.h>
#import <INSCoremedia/INSProtectorClassify.h>
//#import <INSCoremedia/INSCameraJsonParser.h>
#import <INSCoremedia/INSCameraJsonFunctionHandle.h>
#import <INSCoremedia/INSCameraJsonProtoHandle.h>
#import <INSCoremedia/INSAeMonitor.h>
#import <INSCoremedia/INSCameraAttrManagerWrapper.h>
#import <INSCoremedia/INSPreviewPreloader.h>

//image
#import <INSCoreMedia/INSHDRGenerator.h>
#import <INSCoreMedia/INSBlender.h>
#import <INSCoreMedia/INSSeamlessBlender.h>
#import <INSCoreMedia/INSTemplateBlender.h>
#import <INSCoreMedia/INSColorAdjustment.h>
//#import <INSCoreMedia/INSHandDetector.h>
//#import <INSCoreMedia/INSBrillianceEnhancer.h>
#import <INSCoreMedia/INS3DPlanetGenerator.h>
#import <INSCoreMedia/INSSuperNight.h>
#import <INSCoreMedia/INSHDRPlusGenerator.h>
#import <INSCoreMedia/INSAIRawImageGenerator.h>
#import <INSCoreMedia/INSSportsDataUseCase.h>
#import <INSCoreMedia/INSJPGDenoise.h>
#import <INSCoreMedia/INSJpegToH264Encoder.h>

//look here
#import <INSCoreMedia/INSLookHerePoint.h>
#import <INSCoreMedia/INSRenderView+LookHere.h>
#import <INSCoreMedia/INSPointModel.h>
#import <INSCoreMedia/INSPointModel+LookHerePoint.h>
#import <INSCoreMedia/INSPointModel+ScreenRecorderModel.h>
#import <INSCoreMedia/INSFovUtils.h>
#import <INSCoreMedia/INSStabilityUtils.h>
#import <INSCoreMedia/INSDynamicFovController.h>

//projection converter
#import <INSCoreMedia/INSProjectionConverter.h>
#import <INSCoreMedia/INSMultipleConverter.h>
#import <INSCoreMedia/INSMultipleConverterReq.h>
#import <INSCoreMedia/INSMultipleInfo.h>
#import <INSCoreMedia/INSRecursiveAnimation.h>

//floatage
#import <INSCoreMedia/INSFloatageCell.h>
#import <INSCoreMedia/INSFloatageCellManager.h>
#import <INSCoreMedia/INSFloatagePosition.h>
#import <INSCoreMedia/INSFloatageView.h>
#import <INSCoreMedia/INSFloatageDrawProtocol.h>
#import <INSCoreMedia/INSBitmapData.h>
#import <INSCoreMedia/INSFloatageExportDraw.h>

//applet
#import <INSCoreMedia/INSAppletWrapData.h>
#import <INSCoreMedia/INSFaceFeatureDetector.h>
#import <INSCoreMedia/INSStarrySky.h>
#import <INSCoreMedia/INSStarrySky2.h>
#import <INSCoreMedia/INSCloneTrailGenerator.h>
#import <INSCoreMedia/INSCloneShadowGenerator.h>
#import <INSCoreMedia/INSCloneGeneratorConfiguration.h>
#import <INSCoreMedia/INSFlashInfo.h>
#import <INSCoreMedia/INSTimewarp.h>
#import <INSCoreMedia/INSGiantShakeInfo.h>
#import <INSCoreMedia/INSGiantAsteroidAnalyzer.h>
#import <INSCoreMedia/INSTimeflip.h>
#import <INSCoreMedia/INSPhotoBigboom.h>
#import <INSCoreMedia/INSMulticam.h>
#import <INSCoreMedia/INSMulticam2.h>
#import <INSCoreMedia/INSOneTakeWrap.h>
#import <INSCoreMedia/INSOneTakeData.h>
#import <INSCoreMedia/INSOneTakeAnimation.h>
#import <INSCoreMedia/INSOneTakeUtils.h>
#import <INSCoreMedia/INSRemovePerson2.h>
#import <INSCoreMedia/INSMultiFrameDelayGenerator.h>
#import <INSCoreMedia/INSMultiFrameDelayWrapData.h>
#import <INSCoreMedia/INSShadowDancingGenerator.h>
#import <INSCoreMedia/INSShadowDancingWrapData.h>
#import <INSCoreMedia/INSPassByWarpData.h>
#import <INSCoreMedia/INSPassByAnalyzer.h>
#import <INSCoreMedia/INSPassBySequence.h>
#import <INSCoreMedia/INSPassBySequenceParser.h>
#import <INSCoreMedia/INSRoboticArmGenerator.h>
#import <INSCoreMedia/INSCollageDanceGenerator.h>
#import <INSCoreMedia/INSCollageDanceWrapData.h>
#import <INSCoreMedia/INSCycleCloneGenerator.h>
#import <INSCoreMedia/INSCycleCloneWrapData.h>
#import <INSCoreMedia/INSFlyOutEarthGenerator.h>
#import <INSCoreMedia/INSFlyOutEarthAnimation.h>
#import <INSCoreMedia/INSStrangeAnimation.h>
#import <INSCoreMedia/INSStrangeGenerator.h>
#import <INSCoreMedia/INSCinelapseWarpData.h>
#import <INSCoreMedia/INSCinelapseAnimation.h>
#import <INSCoreMedia/INSRoadFlowBackgorundGenerator.h>
#import <INSCoreMedia/INSRoadFlowPersonSegmentor.h>
#import <INSCoreMedia/INSRoadFlowResourceManager.h>
#import <INSCoreMedia/INSFlashingGraffitiPersonSegmentor.h>
#import <INSCoreMedia/INSFlashingGraffitiResourceManager.h>
#import <INSCoreMedia/INSSkySegmentationV2Segmentor.h>
#import <INSCoreMedia/INSSkySegmentationV2ResourceManager.h>
#import <INSCoreMedia/INSMoveSceneGenerator.h>
#import <INSCoreMedia/INSMoveSceneAnimation.h>
#import <INSCoreMedia/INSThumbnailDetect.h>
#import <INSCoreMedia/INSSimilarityCut.h>
#import <INSCoreMedia/INSOutputVideo.h>
#import <INSCoreMedia/INSCacheData.h>
#import <INSCoreMedia/INSPair.h>
#import <INSCoreMedia/INSSelfieStickRemove.h>
#import <INSCoreMedia/INSAppletPersonDetect.h>

//display
#import <INSCoreMedia/INSDisplay.h>
#import <INSCoreMedia/INSDisplayConfigManager.h>

//json serialize
#import <INSCoreMedia/INSJsonSerializeTool.h>
#import <INSCoreMedia/INSJsonSerializeMultiview.h>
#import <INSCoreMedia/INSJsonSerializeDisplay.h>
#import <INSCoreMedia/INSJsonSerializeAnimation.h>



//Metal
#import <INSCoreMedia/INSMetalView.h>
#import <INSCoreMedia/INSRenderModelType.h>
#import <INSCoreMedia/INSRenderModel.h>
#import <INSCoreMedia/INSCompositeRenderModel.h>
#import <INSCoreMedia/INSCompositeSetup.h>
#import <INSCoreMedia/INSRenderModelUpdate.h>
#import <INSCoreMedia/INSMetalFilter.h>

#import <INSCoreMedia/INSStabilizer.h>
#import <INSCoreMedia/INSSequenceStabilizer.h>
#import <INSCoreMedia/INSRuntimeStabBuilder.h>
#import <INSCoreMedia/INSRuntimeStabilizer.h>
#import <INSCoreMedia/INSStabilizerPreCalculator.h>
#import <INSCoreMedia/INSStabCloudCache.h>

#import <INSCoreMedia/INSLiveStabilizer.h>

#import <INSCoreMedia/INSAsset.h>
#import <INSCoreMedia/INSImageAsset.h>
#import <INSCoreMedia/INSVideoAsset.h>
#import <INSCoreMedia/INSExtraInfoAsset.h>
#import <INSCoreMedia/INSAssetInfo.h>
#import <INSCoreMedia/INSCloudAsset.h>
#import <INSCoreMedia/INSHybridRender.h>
#import <INSCoreMedia/INSHybridRender+Camera.h>
#import <INSCoreMedia/INSMetalOffscreenRender.h>
#import <INSCoreMedia/INSSampleGroup.h>
#import <INSCoreMedia/INSMediaSampleList.h>
#import <INSCoreMedia/INSMediaSample.h>
#import <INSCoreMedia/INSMediaSampleMeta.h>
#import <INSCoreMedia/INSIdxTimed.h>
#import <INSCoreMedia/INSStabilizerExtension.h>

#import <INSCoreMedia/INSDeepTracker.h>
#import <INSCoreMedia/INSDeepTrackerConfiguration.h>
#import <INSCoreMedia/INSDeepTrackerResult.h>

#import <INSCoreMedia/INSFMGTrackerOnline.h>
#import <INSCoreMedia/INSFMGTrackerConfiguration.h>
#import <INSCoreMedia/INSFmgPanoStitch.h>
#import <INSCoreMedia/INSFmgPanoStitchVideo.h>
#import <INSCoreMedia/INSSequenceAnalysis.h>
#import <INSCoreMedia/INSSequenceAnalysisStandAlone.h>
#import <INSCoreMedia/INSFMGSceneClassifyOnline.h>
#import <INSCoreMedia/INSFMGSceneClassifyConfiguration.h>
#import <INSCoreMedia/INSFMGBasketballOnline.h>
#import <INSCoreMedia/INSFMGBasketballConfiguration.h>

//Metal filter
#import <INSCoreMedia/INSMetalBlurFilter.h>
#import <INSCoreMedia/INSMetalCartoonFilter.h>
#import <INSCoreMedia/INSMetalColorAdjustFilter.h>
#import <INSCoreMedia/INSMetalColorPlusFilter.h>
#import <INSCoreMedia/INSMetalColorRestorationUnderWaterFilter.h>
#import <INSCoreMedia/INSMetalFilter.h>
#import <INSCoreMedia/INSMetalSharpnessFilter.h>
#import <INSCoreMedia/INSMetalBlurBackgroundFilter.h>
#import <INSCoreMedia/INSMetalGaussianFilter.h>
#import <INSCoreMedia/INSMetalRadialBlurFilter.h>
#import <INSCoreMedia/INSMetalSkySegFilter.h>
#import <INSCoreMedia/INSMetalMirrorFlipFilter.h>
#import <INSCoreMedia/INSMetalLutFilter.h>
#import <INSCoreMedia/INSMetalStickerMapFilter.h>
#import <INSCoreMedia/INSMetalNativeFilterBase.h>
#import <INSCoreMedia/INSMetalNativeFilterListener.h>
#import <INSCoreMedia/INSMetalBasketballHighlightsFilter.h>
#import <INSCoreMedia/INSUnderWaterPrecompution2.h>
#import <INSCoreMedia/INSMetalWaterMarkFilter.h>
#import <INSCoreMedia/INSImageDecoder.h>


#import <INSCoreMedia/INSRenderSession.h>
#import <INSCoreMedia/INSPreviewerInput.h>
#import <INSCoreMedia/INSPreviewerOutput.h>
#import <INSCoreMedia/INSPreviewerRenderSession.h>
#import <INSCoreMedia/INSSequenceSource.h>
#import <INSCoreMedia/INSInstaCameraSession.h>
#import <INSCoreMedia/INSInstaCameraSessionConfig.h>
#import <INSCoreMedia/INSInstaCameraLiveParam.h>
#import <INSCoreMedia/INSInstaCameraHistogramParam.h>
#import <INSCoreMedia/INSMetalExporter2Session.h>
#import <INSCoreMedia/INSOffscreenRenderSession.h>
#import <INSCoreMedia/INSOffscreenMediaInput.h>
#import <INSCoreMedia/INSOffscreenRenderOutput.h>
#import <INSCoreMedia/INSSampleData.h>
#import <INSCoreMedia/INSPlaneImageScaleInfo.h>

#import <INSCoreMedia/INSFiltersInfo.h>
#import <INSCoreMedia/INSPanGesture.h>
#import <INSCoreMedia/INSPinchGesture.h>
#import <INSCoreMedia/INSGravitySensing.h>
#import <INSCoreMedia/INSNvFilterInfo.h>


#import <INSCoreMedia/INSRenderSessionResult.h>
#import <INSCoreMedia/INSRenderSessionRequest.h>
#import <INSCoreMedia/INSRenderSessionResultKeys.h>
#import <INSCoreMedia/INSRenderSessionRequestKeys.h>
#import <INSCoreMedia/INSRenderSessionResultValues.h>
#import <INSCoreMedia/INSRenderSessionRequestValues.h>

#import <INSCoreMedia/INSSuperRecord.h>

#import <INSCoreMedia/INSTransformMergeEffect.h>


#import <INSCoreMedia/INSCameraControlRes.h>
#import <INSCoreMedia/INSFovDistanceReq.h>
#import <INSCoreMedia/INSTemplateAnimationReq.h>
#import <INSCoreMedia/INSPanoTransPlusAnimation.h>
#import <INSCoreMedia/INSSnapshotInfoReq.h>
#import <INSCoreMedia/INSLookHerePointReq.h>
#import <INSCoreMedia/INSPanoTransPlusAnimationParam.h>
#import <INSCoreMedia/INSSetLogoInfoReq.h>

#import <INSCoreMedia/INSForwardAnalyze.h>
#import <INSCoreMedia/INSHerofollowAnalyze.h>
#import <INSCoreMedia/INSSaliencyAnalyze.h>
#import <INSCoreMedia/INSMultiTargetAnalyze.h>
#import <INSCoreMedia/INSGeneratorInput.h>
#import <INSCoreMedia/INSGeneratorOutput.h>
#import <INSCoreMedia/INSAnimationGenerator.h>
#import <INSCoreMedia/INSDataCompatible.h>
#import <INSCoreMedia/INSVideoSampleGroupTimeInfo.h>
#import <INScoreMedia/INSInstaPanoInfoReq.h>
#import <INScoreMedia/INSFlatPanoInfoReq.h>

#import <INSCoreMedia/INSProposalParser.h>
#import <INSCoreMedia/INSSnapAnimation.h>
#import <INSCoreMedia/INSAutoFrameManager.h>
#import <INSCoreMedia/INSAutoFrameSerializer.h>
#import <INSCoreMedia/INSAutoPanoCutFilter.h>
#import <INSCoreMedia/INSHorizontalCorrector.h>
#import <INSCoreMedia/INSAutoSeekVideoFrameExtracter.h>
// for app INSBasicBridge.h compile issue
#import <INSCoreMedia/NvsVideoEffect+Custom.h>
#import <INSCoreMedia/NvsEffect+Custom.h>
#import <INSCoreMedia/INSFrameListener.h>
//#import <INSCoreMedia/AutoPano2Animation.h>
//#import <INSCoreMedia/AutoPanoTubeAnimation.h>
//#import <INSCoreMedia/AutoPanoTube.h>
#import <INSCoreMedia/FovTool.h>
#import <INSCoreMedia/INSApeiVideoAssetParser.h>
#import <INSCoreMedia/INSBigboomTracksWrapper.h>
#import <INSCoreMedia/INSBestViewAlgorithmWrapper.h>
#import <INSCoreMedia/INSDebugConfig.h>
#import <INSCoreMedia/INSAPeiFrontendAlgo.h>
#import <INSCoreMedia/INSFrameExtractor.h>
#import <INSCoreMedia/INSExtractorParam.h>
#import <INSCoreMedia/INSVirtualGimbal.h>
#import <INSCoreMedia/INSGimbalDataFrame.h>
#import <INSCoreMedia/INSVirtualGimbalDataSource.h>
#import <INSCoreMedia/INSVirtualGimbalRecorder.h>
#import <INSCoreMedia/INSVirtualGimbalReq.h>

//analyze algo
#import <INSCoreMedia/INSAnalyzeDelegate.h>
#import <INSCoreMedia/INSAnalyzeRunner.h>
#import <INSCoreMedia/INSAnalyzeResultBase.h>
#import <INSCoreMedia/INSAnalyzeConfigBase.h>

#import <INSCoreMedia/INSAnalyzeResultAutoEditorV3.h>
#import <INSCoreMedia/INSAnalyzeConfigAutoEditorV3.h>
#import <INSCoreMedia/INSAnalyzeConfigApeiBestView.h>
#import <INSCoreMedia/INSAnalyzeResultApeiBestView.h>
#import <INSCoreMedia/INSAPeiFrontendAlgoResult.h>
#import <INSCoreMedia/INSAnalyzeConfigApeiBackEnd.h>
#import <INSCoreMedia/INSAnalyzeResultApeiBackEnd.h>
#import <INSCoreMedia/INSApeiModelManager.h>

#import <INSCoreMedia/INSAnalyzerConfigHero.h>
#import <INSCoreMedia/INSAnalyzerResultHero.h>

#import <INSCoreMedia/INSAnalyzerConfigHeroV2.h>
#import <INSCoreMedia/INSAnalyzerResultHeroV2.h>

#import <INSCoreMedia/INSAnalyzerConfigForward.h>
#import <INSCoreMedia/INSAnalyzeResultForward.h>

#import <INSCoreMedia/INSAnalyzeConfigAutoEditorV35.h>
#import <INSCoreMedia/INSAnalyzeResultAutoEditorV35.h>
#import <INSCoreMedia/INSApeiCyclingAlgoResult.h>
#import <INSCoreMedia/INSAPeiCyclingAlgo.h>
#import <INSCoreMedia/INSAnimationOfSwift.h>


#import <INSCoreMedia/INSAnalyzerConfigPanoEditFront.h>
#import <INSCoreMedia/INSAnalyzerResultPanoEditFront.h>

#import <INSCoreMedia/INSAnalyzerConfigPanoEditFilter.h>
#import <INSCoreMedia/INSAnalyzerResultPanoEditFilter.h>

//
#import <INSCoreMedia/INSDetector.h>
#import <INSCoreMedia/INSExtraInfoWriter.h>

// for app INSBasicBridge.h compile issue
#import <INSCoreMedia/NvsVideoEffect+Custom.h>
#import <INSCoreMedia/NvsEffect+Custom.h>
#import <INSCoreMedia/INSFrameListener.h>
#import <INSCoreMedia/INSFrameEncoder.h>
#import <INSCoreMedia/INSPacketDecoder.h>




#import <INSCoreMedia/INSRectSpherePointReq.h>
#import <INSCoreMedia/INSGyroFilterRecorder.h>
#import <INSCoreMedia/INSGyroFilterUtils.h>
#import <INSCoreMedia/INSLiveStabilizer.h>

#import <INSCoreMedia/INSFovInterpCurveTool.h>
#import <INSCoreMedia/INSFovCurveEyePoint.h>
#import <INSCoreMedia/INSPackConfig.h>
#import <INSCoreMedia/INSModelIdValidator.h>
#import <INSCoreMedia/INSFreeFootage.h>

#import <INSCoreMedia/NSError+description.h>
#import <INSCoreMedia/INSIdleAnalyzeAsset.h>
#import <INSCoreMedia/INSFileMan.h>
#import <INSCoreMedia/INSFileManAlgo.h>
#import <INSCoreMedia/INSFileManApei.h>

#import <INSCoreMedia/INSFileManHighLight.h>
#import <INSCoreMedia/INSApeiRecorder.h>
#import <INSCoreMedia/INSCameraAnimation2.h>
#import <INSCoreMedia/INSAnalyzeAlgoStat.h>
#import <INSCoreMedia/INSAlgoModelWatchDog.h>
#import <INSCoreMedia/INSExporter2AutoExposureParam.h>
#import <INSCoreMedia/INSExporter2PostSharpenParam.h>
#import <INSCoreMedia/INSExporter2BeautyFaceParam.h>
#import <INSCoreMedia/INSBeispStaticData.h>
#import <INSCoreMedia/INSBeispDynamicData.h>

#import <INSCoreMedia/INSAnalyzeConfigHybridEdit.h>
#import <INSCoreMedia/INSAnalyzerResultHybridEdit.h>
#import <INSCoreMedia/INSTemplateTypeHybridEdit.h>

#import <INSCoreMedia/INSDebugController.h>
#import <INSCoreMedia/INSFcpDynamicStabConfigParamTool.h>
#import <INSCoreMedia/INSUnifyAnimation.h>

#import <INSCoreMedia/INSRollAngleCalculator.h>

#import <INSCoreMedia/INSFovEyePointRatioFilter.h>
#import <INSCoreMedia/INSApeiEstimate.h>

#import <INSCoreMedia/INSVideoStreamEncapsulator.h>
#import <INSCoreMedia/INSCaptureBeautyInfo.h>
