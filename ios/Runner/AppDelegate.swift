import Flutter
import UIKit
import ARKit
import AVFoundation
import AVKit

#if canImport(INSCameraSDK)
import INSCameraSDK
import INSCameraServiceSDK
#endif

#if canImport(INSCoreMedia)
import INSCoreMedia
#endif

@main
@objc class AppDelegate: FlutterAppDelegate {
  private let cameraChannelName = "com.example.sitewalk/camera"
  private var cameraController: Insta360CameraController?

  override func application(
    _ application: UIApplication,
    didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]?
  ) -> Bool {
    GeneratedPluginRegistrant.register(with: self)

    if let flutterController = window?.rootViewController as? FlutterViewController {
      let channel = FlutterMethodChannel(
        name: cameraChannelName,
        binaryMessenger: flutterController.binaryMessenger
      )
      let controller = Insta360CameraController(channel: channel, rootViewController: flutterController)
      cameraController = controller

      channel.setMethodCallHandler { [weak controller] call, result in
        controller?.handle(call, result: result)
      }
    }

    return super.application(application, didFinishLaunchingWithOptions: launchOptions)
  }

  override func applicationWillTerminate(_ application: UIApplication) {
    cameraController?.cleanup()
    super.applicationWillTerminate(application)
  }
}

private func sitewalkFps(from arguments: [String: Any]?) -> Double {
  guard let rawFps = arguments?["fps"] else {
    return 10.0
  }

  let fps: Double?
  if let number = rawFps as? NSNumber {
    fps = number.doubleValue
  } else if let string = rawFps as? String {
    fps = Double(string)
  } else {
    fps = nil
  }

  guard let fps, fps > 0 else {
    return 10.0
  }
  return fps
}

#if canImport(INSCameraSDK)
final class Insta360CameraController {
  private let channel: FlutterMethodChannel
  private weak var rootViewController: UIViewController?
  private lazy var trajectoryController = TrajectoryController(channel: channel)
  private var isConnected = false
  private var isRecording = false
  private var lastVideoPath: String?
  private var lastLocalVideoPath: String?
  private var heartbeatTimer: Timer?
  private var connectionPollTimer: Timer?
  private var connectionDeadline: Date?
  private var downloadWatchdogTimer: Timer?
  private var lastDownloadProgressAt: Date?
  private var lastDownloadProgress = 0.0
  private var expectedVideoDownloadPath: String?
  private var videoDownloadCacheDir: URL?
  private var wasIdleTimerDisabledBeforeDownload = false
  private var videoDownloadResult: FlutterResult?
  private var stopRecordingResult: FlutterResult?
  private var stopRecordingTimeoutTimer: Timer?
#if canImport(INSCoreMedia)
  private var fileDownloader: INSFileDownloader?
  private var previewDownloader: INSFileDownloader?
#endif

  init(channel: FlutterMethodChannel, rootViewController: UIViewController? = nil) {
    self.channel = channel
    self.rootViewController = rootViewController
  }

  func handle(_ call: FlutterMethodCall, result: @escaping FlutterResult) {
    switch call.method {
    case "connectCamera":
      connectCamera(result)
    case "disconnectCamera":
      disconnectCamera(result)
    case "takePicture":
      takePicture(result)
    case "startRecording":
      startRecording(result)
    case "stopRecording":
      stopRecording(result)
    case "downloadLastVideo":
      downloadLastVideo(call.arguments as? [String: Any], result: result)
    case "processLocalOrbslam3Video":
      trajectoryController.processLocalOrbslam3Video(call.arguments as? [String: Any], result: result)
    case "switchMode":
      let arguments = call.arguments as? [String: Any]
      switchMode(arguments?["mode"] as? String, result)
    case "getCameraInfo":
      getCameraInfo(result)
    case "previewLastVideo":
      previewLastVideo(result)
    case "openLivePreview", "closeLivePreview":
      result(true)
    case "startLiveSlamSession":
      trajectoryController.startLiveSlamSession(call.arguments as? [String: Any], result: result)
    case "stopLiveSlamSession":
      trajectoryController.stopLiveSlamSession(result: result)
    case "startTrajectorySession":
      trajectoryController.start(call.arguments as? [String: Any], result: result)
    case "stopTrajectorySession":
      trajectoryController.stop(
        call.arguments as? [String: Any],
        fallbackVideoPath: lastLocalVideoPath,
        result: result
      )
    case "getLastTrajectory":
      trajectoryController.getLastTrajectory(result)
    case "exportLastTrajectory":
      trajectoryController.exportLastTrajectory(result)
    case "shareLastCapture":
      trajectoryController.shareLastCapture(
        videoPath: lastLocalVideoPath,
        presenter: rootViewController,
        result: result
      )
    default:
      result(FlutterMethodNotImplemented)
    }
  }

  func cleanup() {
    trajectoryController.cleanup()
    heartbeatTimer?.invalidate()
    connectionPollTimer?.invalidate()
    downloadWatchdogTimer?.invalidate()
    stopRecordingTimeoutTimer?.invalidate()
    videoDownloadResult = nil
    stopRecordingResult = nil
    if isRecording {
      INSCameraManager.shared().commandManager.stopCapture(with: nil) { _, _ in }
    }
    INSCameraManager.socket().shutdown()
  }

  private func connectCamera(_ result: @escaping FlutterResult) {
    notifyFlutter("onCameraConnectionStatus", "Connecting over Wi-Fi...")
    INSCameraManager.socket().setup()
    startHeartbeats()

    connectionDeadline = Date().addingTimeInterval(20)
    connectionPollTimer?.invalidate()
    connectionPollTimer = Timer.scheduledTimer(withTimeInterval: 0.5, repeats: true) { [weak self] timer in
      guard let self else {
        timer.invalidate()
        return
      }

      let state = INSCameraManager.socket().cameraState
      if state.rawValue == 2 {
        timer.invalidate()
        self.isConnected = true
        self.notifyFlutter("onCameraConnected", nil)
        self.updateCameraInfo()
        self.trajectoryController.preloadVocabulary()
      } else if let deadline = self.connectionDeadline, Date() >= deadline {
        timer.invalidate()
        self.isConnected = false
        self.notifyFlutter("onCameraConnectionError", "Connection timed out")
      }
    }

    result(true)
  }

  private func disconnectCamera(_ result: @escaping FlutterResult) {
    connectionPollTimer?.invalidate()
    heartbeatTimer?.invalidate()
    downloadWatchdogTimer?.invalidate()
    stopRecordingTimeoutTimer?.invalidate()
    videoDownloadResult = nil
    stopRecordingResult = nil
    INSCameraManager.socket().shutdown()
    isConnected = false
    isRecording = false
    notifyFlutter("onCameraDisconnected", nil)
    result(true)
  }

  private func takePicture(_ result: @escaping FlutterResult) {
    guard isConnected else {
      result(FlutterError(code: "NOT_CONNECTED", message: "Camera is not connected", details: nil))
      return
    }

    INSCameraManager.shared().commandManager.takePicture(with: nil) { error, optionInfo in
      if let error {
        result(FlutterError(code: "CAPTURE_FAILED", message: error.localizedDescription, details: nil))
        return
      }

      self.lastVideoPath = optionInfo?.uri
      result(true)
    }
  }

  private func startRecording(_ result: @escaping FlutterResult) {
    guard isConnected else {
      result(FlutterError(code: "NOT_CONNECTED", message: "Camera is not connected", details: nil))
      return
    }
    guard !isRecording else {
      result(FlutterError(code: "ALREADY_RECORDING", message: "Recording is already in progress", details: nil))
      return
    }

    setVideoMode("Video") { [weak self] error in
      guard let self else { return }
      if let error {
        result(FlutterError(code: "MODE_SWITCH_ERROR", message: error.localizedDescription, details: nil))
        return
      }

      INSCameraManager.shared().commandManager.startCapture(with: nil) { error in
        if let error {
          self.isRecording = false
          self.notifyFlutter("onRecordingError", error.localizedDescription)
          result(FlutterError(code: "RECORDING_ERROR", message: error.localizedDescription, details: nil))
          return
        }

        self.isRecording = true
        self.notifyFlutter("onRecordingStarted", nil)
        result(true)
      }
    }
  }

  private func stopRecording(_ result: @escaping FlutterResult) {
    guard isRecording else {
      result(FlutterError(code: "NOT_RECORDING", message: "No recording in progress", details: nil))
      return
    }
    guard stopRecordingResult == nil else {
      result(FlutterError(code: "STOP_RECORDING_BUSY", message: "Stop recording is already in progress", details: nil))
      return
    }

    stopRecordingResult = result
    stopRecordingTimeoutTimer?.invalidate()
    stopRecordingTimeoutTimer = Timer.scheduledTimer(withTimeInterval: 25.0, repeats: false) { [weak self] _ in
      guard let self else { return }
      self.isRecording = false
      self.notifyFlutter("onRecordingError", "Timed out while stopping recording")
      self.completeStopRecording(FlutterError(
        code: "STOP_RECORDING_TIMEOUT",
        message: "Timed out while waiting for the camera to stop recording",
        details: nil
      ))
    }

    INSCameraManager.shared().commandManager.stopCapture(with: nil) { error, videoInfo in
      guard self.stopRecordingResult != nil else { return }
      if let error {
        self.completeStopRecording(FlutterError(code: "STOP_RECORDING_ERROR", message: error.localizedDescription, details: nil))
        return
      }

      self.isRecording = false
      self.lastVideoPath = videoInfo?.uri
      self.lastLocalVideoPath = nil
      self.notifyFlutter("onRecordingStopped", nil)
      self.notifyFlutter("onLastVideoReady", self.lastVideoPath)
      self.completeStopRecording(true)
    }
  }

  private func completeStopRecording(_ value: Any?) {
    guard let result = stopRecordingResult else { return }
    stopRecordingResult = nil
    stopRecordingTimeoutTimer?.invalidate()
    stopRecordingTimeoutTimer = nil
    DispatchQueue.main.async {
      result(value)
    }
  }

  private func downloadLastVideo(_ arguments: [String: Any]?, result: @escaping FlutterResult) {
    let requestedPath = arguments?["videoPath"] as? String
    let captureId = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"

    if let requestedPath, FileManager.default.fileExists(atPath: requestedPath) {
      lastLocalVideoPath = requestedPath
      result(requestedPath)
      return
    }

    guard let remotePath = lastVideoPath, !remotePath.isEmpty else {
      result(FlutterError(code: "NO_VIDEO", message: "No recorded video URI found on the camera yet", details: nil))
      return
    }

    if FileManager.default.fileExists(atPath: remotePath) {
      lastLocalVideoPath = remotePath
      result(remotePath)
      return
    }

    // INSHTTPURLForResourceURI converts the camera's relative URI
    // (e.g. "/DCIM/Camera01/video.insv") into a full http://host:port/... URL.
    // URL(string:) alone cannot do this and produces a "UrlError" from INSFileDownloader.
    let remoteURL = INSHTTPURLForResourceURI(remotePath)

#if canImport(INSCoreMedia)
    do {
      guard videoDownloadResult == nil else {
        result(FlutterError(code: "VIDEO_DOWNLOAD_BUSY", message: "The Insta360 downloader is already busy", details: nil))
        return
      }

      let documents = try FileManager.default.url(
        for: .documentDirectory,
        in: .userDomainMask,
        appropriateFor: nil,
        create: true
      )
      let outputDirectory = documents
        .appendingPathComponent("Downloads", isDirectory: true)
        .appendingPathComponent("Sitewalk", isDirectory: true)
        .appendingPathComponent("Videos", isDirectory: true)
      let cacheDirectory = documents
        .appendingPathComponent("Sitewalk", isDirectory: true)
        .appendingPathComponent("VideoDownloadCache", isDirectory: true)
      try FileManager.default.createDirectory(at: outputDirectory, withIntermediateDirectories: true)
      try FileManager.default.createDirectory(at: cacheDirectory, withIntermediateDirectories: true)

      let safeCaptureId = captureId.replacingOccurrences(
        of: "[^A-Za-z0-9._-]",
        with: "_",
        options: .regularExpression
      )
      // .insv is an MP4 container; AVFoundation won't open it by extension alone.
      let rawExt = remoteURL.pathExtension.lowercased()
      let extensionName = (rawExt.isEmpty || rawExt == "insv") ? "mp4" : rawExt
      let filename = "\(safeCaptureId).\(extensionName)"
      let expectedOutputPath = outputDirectory.appendingPathComponent(filename).path
      fileDownloader = INSFileDownloader(cacheDir: cacheDirectory, cacheCategory: .default)
      expectedVideoDownloadPath = expectedOutputPath
      videoDownloadCacheDir = cacheDirectory
      videoDownloadResult = result
      beginVideoDownloadWatchdog()
      notifyFlutter("onPreviewStatus", "Downloading video...")
      let started = fileDownloader?.downloadURL(
        remoteURL,
        outputDir: outputDirectory,
        rename: filename,
        progress: { [weak self] progress in
          guard let self, self.videoDownloadResult != nil else { return }
          self.lastDownloadProgressAt = Date()
          self.lastDownloadProgress = Double(progress)
          self.notifyFlutter("onPreviewStatus", "Downloading video \(Int(progress * 100))%")
        },
        completion: { [weak self] url, error in
          guard let self else { return }
          guard self.videoDownloadResult != nil else { return }
          if let error {
            self.completeVideoDownload(
              FlutterError(code: "VIDEO_DOWNLOAD_FAILED", message: error.localizedDescription, details: nil)
            )
            return
          }
          self.lastLocalVideoPath = url.path
          self.notifyFlutter("onLastVideoReady", url.path)
          self.completeVideoDownload(url.path)
        }
      ) ?? false

      if !started {
        videoDownloadResult = nil
        finishVideoDownloadWatchdog()
        result(FlutterError(code: "VIDEO_DOWNLOAD_BUSY", message: "The Insta360 downloader is already busy", details: nil))
      }
    } catch {
      videoDownloadResult = nil
      finishVideoDownloadWatchdog()
      result(FlutterError(code: "VIDEO_DOWNLOAD_SETUP_FAILED", message: error.localizedDescription, details: nil))
    }
#else
    result(FlutterError(
      code: "VIDEO_DOWNLOAD_UNAVAILABLE",
      message: "INSCoreMedia is not available, so camera video download cannot run. Pass a local videoPath to processLocalOrbslam3Video for testing.",
      details: nil
    ))
#endif
  }

  private func beginVideoDownloadWatchdog() {
    wasIdleTimerDisabledBeforeDownload = UIApplication.shared.isIdleTimerDisabled
    UIApplication.shared.isIdleTimerDisabled = true
    lastDownloadProgressAt = Date()
    startHeartbeats()
    downloadWatchdogTimer?.invalidate()
    downloadWatchdogTimer = Timer.scheduledTimer(withTimeInterval: 5.0, repeats: true) { [weak self] _ in
      guard let self else { return }
      guard let lastProgress = self.lastDownloadProgressAt else { return }
      let stalledFor = Date().timeIntervalSince(lastProgress)
      if self.lastDownloadProgress >= 0.98, stalledFor > 12,
         let expectedPath = self.expectedVideoDownloadPath {
        // INSFileDownloader writes to cacheDir first then moves to outputDir on
        // completion. The completion callback sometimes never fires (~98% stall),
        // so check both locations before giving up.
        let filename = (expectedPath as NSString).lastPathComponent
        let candidatePaths: [String] = [
          expectedPath,
          self.videoDownloadCacheDir?.appendingPathComponent(filename).path
        ].compactMap { $0 }
        if let foundPath = candidatePaths.first(where: { FileManager.default.fileExists(atPath: $0) }) {
          self.lastLocalVideoPath = foundPath
          self.notifyFlutter("onLastVideoReady", foundPath)
          self.completeVideoDownload(foundPath)
          return
        }
      }
      if stalledFor > 45 {
        self.fileDownloader?.interrupt()
        self.notifyFlutter("onPreviewError", "Video download stalled. Reconnect to the camera Wi-Fi and try again.")
        self.completeVideoDownload(FlutterError(
          code: "VIDEO_DOWNLOAD_STALLED",
          message: "Video download stalled for more than 45 seconds. Reconnect to the camera Wi-Fi and try again.",
          details: nil
        ))
      }
    }
  }

  private func completeVideoDownload(_ value: Any?) {
    guard let result = videoDownloadResult else { return }
    videoDownloadResult = nil
    // INSFileDownloader fires its completion on a background thread.
    // finishVideoDownloadWatchdog touches UIApplication and Timer — both require main thread.
    DispatchQueue.main.async { [weak self] in
      self?.finishVideoDownloadWatchdog()
      result(value)
    }
  }

  private func finishVideoDownloadWatchdog() {
    downloadWatchdogTimer?.invalidate()
    downloadWatchdogTimer = nil
    lastDownloadProgressAt = nil
    lastDownloadProgress = 0.0
    expectedVideoDownloadPath = nil
    videoDownloadCacheDir = nil
    UIApplication.shared.isIdleTimerDisabled = wasIdleTimerDisabledBeforeDownload
  }

  private func switchMode(_ mode: String?, _ result: @escaping FlutterResult) {
    guard isConnected else {
      result(FlutterError(code: "NOT_CONNECTED", message: "Camera is not connected", details: nil))
      return
    }

    setVideoMode(mode) { error in
      if let error {
        result(FlutterError(code: "MODE_SWITCH_ERROR", message: error.localizedDescription, details: nil))
        return
      }
      result(true)
    }
  }

  private func getCameraInfo(_ result: @escaping FlutterResult) {
    guard isConnected else {
      result(FlutterError(code: "NOT_CONNECTED", message: "Camera is not connected", details: nil))
      return
    }

    let optionTypes = [
      NSNumber(value: INSCameraOptionsType.batteryStatus.rawValue),
      NSNumber(value: INSCameraOptionsType.storageState.rawValue)
    ]

    INSCameraManager.shared().commandManager.getOptionsWithTypes(optionTypes) { error, options, _ in
      if let error {
        result(FlutterError(code: "INFO_ERROR", message: error.localizedDescription, details: nil))
        return
      }

      let battery = options?.batteryStatus?.batteryLevel ?? 0
      let freeSpace = Double(options?.storageStatus?.freeSpace ?? 0)
      let freeGB = freeSpace / 1024.0 / 1024.0 / 1024.0
      result([
        "battery": "\(battery)%",
        "storage": String(format: "%.2f GB free", freeGB)
      ])
    }
  }

  private func previewLastVideo(_ result: @escaping FlutterResult) {
    // If already downloaded, play immediately.
    if let localPath = lastLocalVideoPath,
       !localPath.isEmpty,
       FileManager.default.fileExists(atPath: localPath) {
      result(true)
      DispatchQueue.main.async { [weak self] in self?.presentVideoPlayer(at: localPath) }
      return
    }

    guard let remotePath = lastVideoPath, !remotePath.isEmpty else {
      result(FlutterError(code: "NO_VIDEO", message: "No recorded video URL found on the camera yet", details: nil))
      return
    }

    // Remote path is already a local file (e.g. simulator / direct path).
    if FileManager.default.fileExists(atPath: remotePath) {
      lastLocalVideoPath = remotePath
      result(true)
      DispatchQueue.main.async { [weak self] in self?.presentVideoPlayer(at: remotePath) }
      return
    }

    let remoteURL = INSHTTPURLForResourceURI(remotePath)

    // Return immediately so Flutter doesn't block; download happens async.
    result(true)
    notifyFlutter("onPreviewStatus", "Downloading preview...")

#if canImport(INSCoreMedia)
    do {
      let cacheDir = try FileManager.default.url(
        for: .cachesDirectory,
        in: .userDomainMask,
        appropriateFor: nil,
        create: true
      ).appendingPathComponent("Sitewalk/Previews", isDirectory: true)
      try FileManager.default.createDirectory(at: cacheDir, withIntermediateDirectories: true)

      let fileName = remoteURL.deletingPathExtension().lastPathComponent.isEmpty
        ? "preview"
        : remoteURL.deletingPathExtension().lastPathComponent
      let rawPreviewExt = remoteURL.pathExtension.lowercased()
      let ext = (rawPreviewExt.isEmpty || rawPreviewExt == "insv") ? "mp4" : rawPreviewExt
      let outputName = "\(fileName).\(ext)"

      previewDownloader = INSFileDownloader(cacheDir: cacheDir, cacheCategory: .default)
      let started = previewDownloader?.downloadURL(
        remoteURL,
        outputDir: cacheDir,
        rename: outputName,
        progress: { [weak self] progress in
          self?.notifyFlutter("onPreviewStatus", "Downloading preview \(Int(progress * 100))%")
        },
        completion: { [weak self] url, error in
          guard let self else { return }
          if let error {
            self.notifyFlutter("onPreviewError", error.localizedDescription)
            return
          }
          self.notifyFlutter("onPreviewStatus", "Preview ready")
          DispatchQueue.main.async { self.presentVideoPlayer(at: url.path) }
        }
      ) ?? false

      if !started {
        notifyFlutter("onPreviewError", "Preview download could not start (downloader busy)")
      }
    } catch {
      notifyFlutter("onPreviewError", error.localizedDescription)
    }
#else
    notifyFlutter("onPreviewError", "Preview download requires INSCoreMedia. Copy the Insta360 iOS .xcframework files into ios/Insta360SDK/Frameworks, then run pod install.")
#endif
  }

  private func presentVideoPlayer(at path: String) {
    guard let presenter = rootViewController else { return }
    let url = URL(fileURLWithPath: path)
    let player = AVPlayer(url: url)
    let playerVC = AVPlayerViewController()
    playerVC.player = player
    presenter.present(playerVC, animated: true) {
      player.play()
    }
  }

  private func setVideoMode(_ mode: String?, completion: @escaping (Error?) -> Void) {
    let options = INSCameraOptions()
    let types: [INSCameraOptionsType]

    switch mode {
    case "Photo":
      options.photoSubMode = 0
      types = [.photoSubMode]
    case "Timelapse":
      options.videoSubMode = 2
      types = [.videoSubMode]
    default:
      options.videoSubMode = 0
      types = [.videoSubMode]
    }

    let optionTypes = types.map { NSNumber(value: $0.rawValue) }
    INSCameraManager.shared().commandManager.setOptions(options, forTypes: optionTypes) { error, _ in
      completion(error)
    }
  }

  private func updateCameraInfo() {
    getCameraInfo { [weak self] value in
      guard let self, let info = value as? [String: String] else { return }
      self.notifyFlutter("onBatteryUpdate", info["battery"]?.replacingOccurrences(of: "%", with: ""))
      self.notifyFlutter("onStorageUpdate", info["storage"])
    }
  }

  private func startHeartbeats() {
    heartbeatTimer?.invalidate()
    heartbeatTimer = Timer.scheduledTimer(withTimeInterval: 0.5, repeats: true) { [weak self] _ in
      guard let self else { return }
      let state = INSCameraManager.socket().cameraState
      guard state.rawValue == 2 else {
        if self.isConnected {
          self.isConnected = false
          self.notifyFlutter("onCameraDisconnected", nil)
        }
        return
      }
      INSCameraManager.shared().commandManager.sendHeartbeats(with: nil)
    }
  }

  private func notifyFlutter(_ method: String, _ arguments: Any?) {
    DispatchQueue.main.async {
      self.channel.invokeMethod(method, arguments: arguments)
    }
  }
}

final class TrajectoryController: NSObject, ARSessionDelegate {
  private let channel: FlutterMethodChannel
  private let session = ARSession()
  private let offlineQueue = DispatchQueue(label: "sitewalk.orbslam3.ios.offline", qos: .utility)
  private let offlineProcessor = Orbslam3OfflineProcessor()
  private var liveProcessor: Orbslam3LiveProcessor?
  private var liveSlamMediaSession: INSCameraMediaSession?
  private var isTracking = false
  private var captureId: String?
  private var source = "arkit"
  private var startedAt: Double?
  private var endedAt: Double?
  private var lastSampleAt: TimeInterval = 0
  private var lastTrackingStatusAt: TimeInterval = 0
  private var points: [[String: Double]] = []
  private var exportPath: String?
  private var metadata: [String: Any] = [:]

  init(channel: FlutterMethodChannel) {
    self.channel = channel
    super.init()
    session.delegate = self
  }

  func start(_ arguments: [String: Any]?, result: @escaping FlutterResult) {
    guard !isTracking else {
      result(FlutterError(code: "TRAJECTORY_ACTIVE", message: "A trajectory session is already running", details: nil))
      return
    }

    let requestedSource = (arguments?["source"] as? String)?.lowercased() ?? "arkit"

    if requestedSource == "orbslam3" || requestedSource == "insta360_slam" {
      source = Orbslam3OfflineProcessor.isBackendAvailable() ? "orbslam3_ios" : "arkit"
    } else if requestedSource == "xrslam" {
      // XRSLAM has no iOS integration yet; silently degrade to ARKit so the
      // trajectory session still succeeds and the UI keeps working.
      source = "arkit"
    } else {
      source = requestedSource
    }

    if source != "orbslam3_ios" {
      guard ARWorldTrackingConfiguration.isSupported else {
        result(FlutterError(code: "ARKIT_UNAVAILABLE", message: "ARKit world tracking is not supported on this device", details: nil))
        return
      }
    }

    captureId = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"
    startedAt = Date().timeIntervalSince1970
    endedAt = nil
    exportPath = nil
    metadata = [:]
    if requestedSource == "orbslam3" || requestedSource == "insta360_slam", source == "arkit" {
      metadata = [
        "requestedSource": requestedSource,
        "fallbackReason": Orbslam3OfflineProcessor.backendStatus()
      ]
    }
    lastSampleAt = 0
    lastTrackingStatusAt = 0
    points.removeAll()
    isTracking = true

    if source != "orbslam3_ios" {
      let configuration = ARWorldTrackingConfiguration()
      configuration.planeDetection = []
      configuration.worldAlignment = .gravity
      session.run(configuration, options: [.resetTracking, .removeExistingAnchors])
    }

    let status = source == "orbslam3_ios"
      ? "Waiting for recorded video..."
      : (metadata["fallbackReason"] == nil ? "Tracking with ARKit..." : "Falling back to ARKit...")

    notifyFlutter("onTrajectoryStarted", [
      "captureId": captureId as Any,
      "source": source,
      "startedAt": startedAt as Any,
      "status": status
    ])
    result(true)
  }

  func stop(_ arguments: [String: Any]? = nil, fallbackVideoPath: String? = nil, result: @escaping FlutterResult) {
    let videoPath = (arguments?["videoPath"] as? String) ?? fallbackVideoPath
    let hasVideo = videoPath != nil && !videoPath!.isEmpty

    if !isTracking {
      if hasVideo {
        // Trajectory session already ended (e.g. ARKit fallback completed early) but
        // we still have a video — run ORB-SLAM3 offline processing.
        processOfflineVideo(arguments: arguments, fallbackVideoPath: fallbackVideoPath, result: result)
      } else {
        result(lastPayload())
      }
      return
    }

    isTracking = false
    endedAt = Date().timeIntervalSince1970

    if source == "orbslam3_ios" || hasVideo {
      processOfflineVideo(arguments: arguments, fallbackVideoPath: fallbackVideoPath, result: result)
      return
    }

    session.pause()
    if points.isEmpty {
      metadata["warning"] = "No ARKit samples were captured. Keep the iPhone camera uncovered, allow camera permission, and move the iPhone itself while recording."
    }
    var payload = lastPayload()
    export(payload)
    payload = lastPayload()
    notifyFlutter("onTrajectoryStopped", payload)
    result(payload)
  }

  func getLastTrajectory(_ result: @escaping FlutterResult) {
    guard !points.isEmpty else {
      result(FlutterError(code: "NO_TRAJECTORY", message: "No trajectory has been captured yet", details: nil))
      return
    }
    result(lastPayload())
  }

  func exportLastTrajectory(_ result: @escaping FlutterResult) {
    guard !points.isEmpty else {
      result(FlutterError(code: "NO_TRAJECTORY", message: "No trajectory has been captured yet", details: nil))
      return
    }
    export(lastPayload())
    result(lastPayload())
  }

  func shareLastCapture(
    videoPath: String?,
    presenter: UIViewController?,
    result: @escaping FlutterResult
  ) {
    guard let presenter else {
      result(FlutterError(code: "NO_PRESENTER", message: "Could not open the iOS share sheet", details: nil))
      return
    }

    if !points.isEmpty {
      export(lastPayload())
    }

    var shareURLs: [URL] = []
    if let exportPath, FileManager.default.fileExists(atPath: exportPath) {
      shareURLs.append(URL(fileURLWithPath: exportPath))
    }

    let metadataVideoPath = metadata["videoPath"] as? String
    let candidateVideoPath = [videoPath, metadataVideoPath]
      .compactMap { $0 }
      .first { !$0.isEmpty && FileManager.default.fileExists(atPath: $0) }
    if let candidateVideoPath {
      shareURLs.append(URL(fileURLWithPath: candidateVideoPath))
    }

    for imagePath in imagePathsFromMetadata() where FileManager.default.fileExists(atPath: imagePath) {
      shareURLs.append(URL(fileURLWithPath: imagePath))
    }

    guard !shareURLs.isEmpty else {
      result(FlutterError(code: "NO_EXPORT_FILES", message: "No trajectory JSON, downloaded video, or extracted image file was found", details: nil))
      return
    }

    // Compute total size so the user knows if Mail will reject the attachments.
    // Insta360 X5 videos are typically 2–8 GB; email providers cap attachments at 20–25 MB.
    let totalBytes = shareURLs.reduce(0) { sum, url in
      let attrs = try? FileManager.default.attributesOfItem(atPath: url.path)
      return sum + ((attrs?[.size] as? Int) ?? 0)
    }
    let emailFriendly = totalBytes < 20 * 1024 * 1024  // < 20 MB
    var activityItems: [Any] = shareURLs
    if !emailFriendly {
      // Prepend a plain-text note so the user sees it in any sharing destination.
      let sizeMB = totalBytes / (1024 * 1024)
      let note = "Sitewalk capture (\(sizeMB) MB total). The video and 360° images are too large for email — use AirDrop, Files, or a cloud service instead. The trajectory JSON is small enough for email on its own."
      activityItems.insert(note, at: 0)
    }

    let activity = UIActivityViewController(activityItems: activityItems, applicationActivities: nil)
    if let popover = activity.popoverPresentationController {
      popover.sourceView = presenter.view
      popover.sourceRect = CGRect(
        x: presenter.view.bounds.midX,
        y: presenter.view.bounds.midY,
        width: 1,
        height: 1
      )
      popover.permittedArrowDirections = []
    }
    presenter.present(activity, animated: true)
    result(lastPayload())
  }

  // ── Vocab preload ────────────────────────────────────────────────────────────

  func preloadVocabulary() {
    notifyFlutter("onVocabLoadStatus", "loading")
    offlineProcessor.preloadVocabularyAsync { [weak self] ready, error in
      DispatchQueue.main.async {
        guard let self else { return }
        if ready {
          self.notifyFlutter("onVocabLoadStatus", "ready")
        } else {
          let msg = error?.localizedDescription ?? "Unknown error"
          self.notifyFlutter("onVocabLoadStatus", "error:\(msg)")
        }
      }
    }
  }

  // ── Live SLAM session ────────────────────────────────────────────────────────

  func startLiveSlamSession(_ arguments: [String: Any]?, result: @escaping FlutterResult) {
    guard liveSlamMediaSession == nil else {
      result(FlutterError(code: "LIVE_SLAM_ACTIVE",
                          message: "A live SLAM session is already running", details: nil))
      return
    }

    let captureId  = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"
    let settingsPath = arguments?["settingsPath"] as? String

    // Reset trajectory state for a new capture.
    self.captureId = captureId
    source    = "insta360_live"
    startedAt = Date().timeIntervalSince1970
    endedAt   = nil
    exportPath = nil
    metadata  = [:]
    points.removeAll()
    isTracking = true

    // Create the live processor (creates fishEyeOutput + flatPanoOutput internally).
    let proc = Orbslam3LiveProcessor(channel: channel, processor: offlineProcessor)
    liveProcessor = proc

    // Create and configure the media session.
    let mediaSession = INSCameraMediaSession()
    liveSlamMediaSession = mediaSession

    // Plug outputs.
    // Note: INSCameraMediaSession API — adjust method names to match your SDK version.
    mediaSession.plug(proc.fishEyeOutput)
    mediaSession.plug(proc.flatPanoOutput)

    mediaSession.startRunning { [weak self] error in
      guard let self else { return }
      if let error {
        self.liveProcessor = nil
        self.liveSlamMediaSession = nil
        self.isTracking = false
        DispatchQueue.main.async {
          result(FlutterError(code: "LIVE_SLAM_START_FAILED",
                              message: error.localizedDescription, details: nil))
        }
        return
      }
      proc.start(withCaptureId: captureId, settingsPath: settingsPath)
      DispatchQueue.main.async { result(true) }
    }
  }

  func stopLiveSlamSession(result: @escaping FlutterResult) {
    guard let proc = liveProcessor else {
      result(FlutterError(code: "NO_LIVE_SLAM",
                          message: "No live SLAM session is running", details: nil))
      return
    }

    // stop() blocks until all queues drain, then returns the payload.
    let payloadRaw = proc.stop()
    liveProcessor = nil

    let mediaSession = liveSlamMediaSession
    liveSlamMediaSession = nil
    mediaSession?.stopRunning { _ in }

    // Merge the live payload into TrajectoryController's own state so
    // getLastTrajectory / exportLastTrajectory / shareLastCapture work unchanged.
    applyOfflinePayload(payloadRaw)
    isTracking = false
    endedAt = Date().timeIntervalSince1970

    var payload = lastPayload()
    export(payload)
    payload = lastPayload()
    notifyFlutter("onTrajectoryStopped", payload)
    result(payload)
  }

  // ── Cleanup ──────────────────────────────────────────────────────────────────

  func cleanup() {
    isTracking = false
    session.pause()
    liveProcessor?.stop()
    liveProcessor = nil
    liveSlamMediaSession?.stopRunning { _ in }
    liveSlamMediaSession = nil
    offlineProcessor.shutdown()
  }

  func processLocalOrbslam3Video(_ arguments: [String: Any]?, result: @escaping FlutterResult) {
    let localCaptureId = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"
    guard let videoPath = arguments?["videoPath"] as? String, !videoPath.isEmpty else {
      result(FlutterError(code: "MISSING_VIDEO_PATH", message: "processLocalOrbslam3Video requires a videoPath", details: nil))
      return
    }

    captureId = localCaptureId
    source = "orbslam3_ios"
    startedAt = Date().timeIntervalSince1970
    endedAt = nil
    exportPath = nil
    points.removeAll()
    metadata = [:]
    processOfflineVideo(arguments: arguments, fallbackVideoPath: videoPath, result: result)
  }

  func session(_ session: ARSession, didUpdate frame: ARFrame) {
    guard isTracking else { return }
    guard frame.camera.trackingState.isTracking else {
      let now = Date().timeIntervalSince1970
      if now - lastTrackingStatusAt > 1.5 {
        lastTrackingStatusAt = now
        notifyFlutter("onTrajectoryPoint", ["status": frame.camera.trackingState.sitewalkStatus])
      }
      return
    }

    let now = Date().timeIntervalSince1970
    if now - lastSampleAt < 0.25 {
      return
    }
    lastSampleAt = now

    let transform = frame.camera.transform
    let translation = transform.columns.3
    let quaternion = simd_quatf(transform)
    let point: [String: Double] = [
      "tx": Double(translation.x),
      "ty": Double(translation.y),
      "tz": Double(translation.z),
      "qx": Double(quaternion.vector.x),
      "qy": Double(quaternion.vector.y),
      "qz": Double(quaternion.vector.z),
      "qw": Double(quaternion.vector.w),
      "timestamp": now
    ]
    points.append(point)
    notifyFlutter("onTrajectoryPoint", point)
  }

  func session(_ session: ARSession, didFailWithError error: Error) {
    isTracking = false
    notifyFlutter("onTrajectoryError", error.localizedDescription)
  }

  private func lastPayload() -> [String: Any] {
    var payload: [String: Any] = [
      "captureId": captureId ?? "",
      "source": source,
      "startedAt": startedAt ?? 0,
      "endedAt": endedAt ?? 0,
      "trajectory": points,
      "coordinates": normalizedCoordinates(points),
      "exportPath": exportPath ?? ""
    ]
    if let videoPath = metadata["videoPath"] as? String, !videoPath.isEmpty {
      payload["videoPath"] = videoPath
    }
    let imagePaths = imagePathsFromMetadata()
    if !imagePaths.isEmpty {
      payload["imagePaths"] = imagePaths
    }
    if let imageSamples = metadata["imageSamples"] as? [[String: Any]], !imageSamples.isEmpty {
      payload["imageSamples"] = imageSamples
    }
    if !metadata.isEmpty {
      payload["metadata"] = metadata
    }
    return payload
  }

  private func processOfflineVideo(
    arguments: [String: Any]?,
    fallbackVideoPath: String?,
    result: @escaping FlutterResult
  ) {
    let localCaptureId = captureId ?? "\(Int(Date().timeIntervalSince1970))"
    let videoPath = (arguments?["videoPath"] as? String) ?? fallbackVideoPath
    let settingsPath = arguments?["settingsPath"] as? String
    let vocabularyPath = arguments?["vocabularyPath"] as? String
    let fps = sitewalkFps(from: arguments)

    guard let videoPath, !videoPath.isEmpty else {
      let message = "ORB-SLAM3 iOS needs a local videoPath. Call downloadLastVideo after stopRecording or pass videoPath to stopTrajectorySession/processLocalOrbslam3Video."
      notifyFlutter("onTrajectoryError", message)
      result(FlutterError(code: "MISSING_VIDEO_PATH", message: message, details: nil))
      return
    }

    notifyFlutter("onTrajectoryPoint", ["status": "Video ready. Starting ORB-SLAM3..."])
    UIApplication.shared.isIdleTimerDisabled = true

    // ORBvoc.txt is ~139 MB and takes several minutes to load on device.
    // Fire a timer on the main run loop so the UI shows progress instead of freezing.
    // The timer cancels itself once frame processing begins (first "Processing video" callback).
    var vocabElapsedSeconds = 0
    var vocabTimer: Timer?
    vocabTimer = Timer.scheduledTimer(withTimeInterval: 3.0, repeats: true) { [weak self] timer in
      vocabElapsedSeconds += 3
      self?.notifyFlutter("onTrajectoryPoint", ["status": "Loading ORB-SLAM3 vocabulary... (\(vocabElapsedSeconds)s)"])
    }

    // GCD serial queues only get 512 KB of stack. ORB-SLAM3's TrackMonocular
    // allocates deeply during feature extraction and overflows that limit
    // (__chkstk_darwin / EXC_BAD_ACCESS). Use a Foundation Thread so we can
    // set a stack size that matches the main thread (8 MB).
    let slamThread = Thread { [weak self] in
      guard let self else { return }
      let payload: [AnyHashable: Any]?
      let processorError: NSError?
      do {
        payload = try self.offlineProcessor.processVideo(
          atPath: videoPath,
          captureId: localCaptureId,
          settings: settingsPath,
          vocabulary: vocabularyPath,
          fps: fps,
          progress: { [weak self] status in
            if status.hasPrefix("Processing video") {
              DispatchQueue.main.async { vocabTimer?.invalidate(); vocabTimer = nil }
            }
            self?.notifyFlutter("onTrajectoryPoint", ["status": status])
          }
        )
        processorError = nil
      } catch let error as NSError {
        payload = nil
        processorError = error
      }

      DispatchQueue.main.async {
        vocabTimer?.invalidate()
        vocabTimer = nil
        UIApplication.shared.isIdleTimerDisabled = false
        if let processorError {
          let message = processorError.localizedDescription
          self.metadata = [
            "engine": "ORB-SLAM3 iOS offline monocular",
            "videoPath": videoPath,
            "frameFps": fps,
            "poseCount": 0,
            "backendStatus": Orbslam3OfflineProcessor.backendStatus()
          ]
          self.notifyFlutter("onTrajectoryError", message)
          result(FlutterError(code: "ORBSLAM3_FAILED", message: message, details: processorError.userInfo))
          return
        }

        guard let payload else {
          let message = "ORB-SLAM3 iOS processing did not return a trajectory"
          self.notifyFlutter("onTrajectoryError", message)
          result(FlutterError(code: "ORBSLAM3_EMPTY", message: message, details: nil))
          return
        }

        self.applyOfflinePayload(payload)
        var exportedPayload = self.lastPayload()
        self.export(exportedPayload)
        exportedPayload = self.lastPayload()
        self.notifyFlutter("onTrajectoryStopped", exportedPayload)
        result(exportedPayload)
      }
    }
    slamThread.stackSize = 8 * 1024 * 1024  // 8 MB — matches iOS main thread; GCD default is 512 KB
    slamThread.qualityOfService = .utility
    slamThread.start()
  }

  private func applyOfflinePayload(_ payload: [AnyHashable: Any]) {
    if let source = payload["source"] as? String {
      self.source = source
    }
    if let startedAt = payload["startedAt"] as? Double {
      self.startedAt = startedAt
    }
    if let endedAt = payload["endedAt"] as? Double {
      self.endedAt = endedAt
    }
    if let rawPoints = payload["trajectory"] as? [[String: Any]] {
      points = rawPoints.map { sample in
        sample.compactMapValues { value in
          if let double = value as? Double {
            return double
          }
          if let number = value as? NSNumber {
            return number.doubleValue
          }
          return nil
        }
      }
    }
    if let metadata = payload["metadata"] as? [String: Any] {
      self.metadata = metadata
    }
    if let imagePaths = payload["imagePaths"] as? [String], !imagePaths.isEmpty {
      self.metadata["imagePaths"] = imagePaths
    }
    if let imageSamples = payload["imageSamples"] as? [[String: Any]], !imageSamples.isEmpty {
      self.metadata["imageSamples"] = imageSamples
    }
  }

  private func imagePathsFromMetadata() -> [String] {
    if let paths = metadata["imagePaths"] as? [String] {
      return paths.filter { !$0.isEmpty }
    }
    if let samples = metadata["imageSamples"] as? [[String: Any]] {
      return samples.compactMap { sample in
        guard let path = sample["path"] as? String, !path.isEmpty else {
          return nil
        }
        return path
      }
    }
    return []
  }

  private func normalizedCoordinates(_ samples: [[String: Double]]) -> [[String: Double]] {
    guard !samples.isEmpty else { return [] }

    let xs = samples.map { $0["tx"] ?? 0 }
    let ys = samples.map { $0["tz"] ?? 0 }
    let minX = xs.min() ?? 0
    let maxX = xs.max() ?? minX
    let minY = ys.min() ?? 0
    let maxY = ys.max() ?? minY
    let span = max(max(maxX - minX, maxY - minY), 0.001)

    return samples.map { sample in
      [
        "x": min(max(((sample["tx"] ?? 0) - minX) / span, 0), 1),
        "y": min(max(1 - (((sample["tz"] ?? 0) - minY) / span), 0), 1)
      ]
    }
  }

  private func export(_ payload: [String: Any]) {
    do {
      let base = try FileManager.default.url(
        for: .documentDirectory,
        in: .userDomainMask,
        appropriateFor: nil,
        create: true
      )
      let directory = base
        .appendingPathComponent("Downloads", isDirectory: true)
        .appendingPathComponent("Sitewalk", isDirectory: true)
      try FileManager.default.createDirectory(at: directory, withIntermediateDirectories: true)
      let safeCaptureId = (captureId ?? "\(Int(Date().timeIntervalSince1970))")
        .replacingOccurrences(of: "[^A-Za-z0-9._-]", with: "_", options: .regularExpression)
      let filename = "sitewalk-trajectory-\(safeCaptureId).json"
      let file = directory.appendingPathComponent(filename)
      let data = try JSONSerialization.data(withJSONObject: payload, options: [.prettyPrinted])
      try data.write(to: file)
      exportPath = file.path
    } catch {
      notifyFlutter("onTrajectoryError", error.localizedDescription)
    }
  }

  private func notifyFlutter(_ method: String, _ arguments: Any?) {
    DispatchQueue.main.async {
      self.channel.invokeMethod(method, arguments: arguments)
    }
  }
}

private extension ARCamera.TrackingState {
  var isTracking: Bool {
    if case .normal = self {
      return true
    }
    return false
  }

  var sitewalkStatus: String {
    switch self {
    case .notAvailable:
      return "ARKit tracking unavailable"
    case .limited(let reason):
      switch reason {
      case .initializing:
        return "Initializing ARKit..."
      case .excessiveMotion:
        return "Move the iPhone more slowly"
      case .insufficientFeatures:
        return "Point the iPhone at textured surfaces"
      case .relocalizing:
        return "Relocalizing ARKit..."
      @unknown default:
        return "ARKit tracking limited"
      }
    case .normal:
      return "Tracking with ARKit..."
    }
  }
}
#else
final class Insta360CameraController {
  private let channel: FlutterMethodChannel

  init(channel: FlutterMethodChannel, rootViewController: UIViewController? = nil) {
    self.channel = channel
  }

  func handle(_ call: FlutterMethodCall, result: @escaping FlutterResult) {
    switch call.method {
    case "connectCamera", "disconnectCamera", "takePicture", "startRecording", "stopRecording",
         "switchMode", "getCameraInfo", "previewLastVideo", "openLivePreview", "closeLivePreview",
         "startLiveSlamSession", "stopLiveSlamSession",
         "getLastTrajectory", "exportLastTrajectory", "shareLastCapture", "stopTrajectorySession", "downloadLastVideo":
      result(FlutterError(
        code: "INSTA360_SDK_MISSING",
        message: "Copy the Insta360 iOS .xcframework files into ios/Insta360SDK/Frameworks, then run pod install.",
        details: nil
      ))
    case "processLocalOrbslam3Video":
      let arguments = call.arguments as? [String: Any]
      guard let videoPath = arguments?["videoPath"] as? String, !videoPath.isEmpty else {
        result(FlutterError(code: "MISSING_VIDEO_PATH", message: "processLocalOrbslam3Video requires a videoPath", details: nil))
        return
      }
      let captureId = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"
      let fps = sitewalkFps(from: arguments)
      do {
        let payload = try Orbslam3OfflineProcessor().processVideo(
          atPath: videoPath,
          captureId: captureId,
          settings: arguments?["settingsPath"] as? String,
          vocabulary: arguments?["vocabularyPath"] as? String,
          fps: fps
        )
        result(payload)
      } catch let error as NSError {
        result(FlutterError(code: "ORBSLAM3_FAILED", message: error.localizedDescription, details: error.userInfo))
      }
    case "startTrajectorySession":
      let arguments = call.arguments as? [String: Any]
      let source = (arguments?["source"] as? String)?.lowercased()
      if source == "insta360_slam" || source == "orbslam3" {
        result(FlutterError(
          code: "ORBSLAM3_UNAVAILABLE",
          message: Orbslam3OfflineProcessor.backendStatus(),
          details: nil
        ))
      } else {
        result(FlutterError(
          code: "INSTA360_SDK_MISSING",
          message: "Copy the Insta360 iOS .xcframework files into ios/Insta360SDK/Frameworks, then run pod install.",
          details: nil
        ))
      }
    default:
      result(FlutterMethodNotImplemented)
    }
  }

  func cleanup() {}
}
#endif
