import Flutter
import UIKit
import ARKit
import AVFoundation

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
      let controller = Insta360CameraController(channel: channel)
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

#if canImport(INSCameraSDK)
final class Insta360CameraController {
  private let channel: FlutterMethodChannel
  private lazy var trajectoryController = TrajectoryController(channel: channel)
  private var isConnected = false
  private var isRecording = false
  private var lastVideoPath: String?
  private var lastLocalVideoPath: String?
  private var heartbeatTimer: Timer?
  private var connectionPollTimer: Timer?
  private var connectionDeadline: Date?
#if canImport(INSCoreMedia)
  private var fileDownloader: INSFileDownloader?
#endif

  init(channel: FlutterMethodChannel) {
    self.channel = channel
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
    default:
      result(FlutterMethodNotImplemented)
    }
  }

  func cleanup() {
    trajectoryController.cleanup()
    heartbeatTimer?.invalidate()
    connectionPollTimer?.invalidate()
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

    INSCameraManager.shared().commandManager.stopCapture(with: nil) { error, videoInfo in
      if let error {
        result(FlutterError(code: "STOP_RECORDING_ERROR", message: error.localizedDescription, details: nil))
        return
      }

      self.isRecording = false
      self.lastVideoPath = videoInfo?.uri
      self.lastLocalVideoPath = nil
      self.notifyFlutter("onRecordingStopped", nil)
      self.notifyFlutter("onLastVideoReady", self.lastVideoPath)
      result(true)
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

    guard let remoteURL = URL(string: remotePath) else {
      result(FlutterError(code: "INVALID_VIDEO_URI", message: "Camera returned an invalid video URI: \(remotePath)", details: nil))
      return
    }

#if canImport(INSCoreMedia)
    do {
      let documents = try FileManager.default.url(
        for: .documentDirectory,
        in: .userDomainMask,
        appropriateFor: nil,
        create: true
      )
      let outputDirectory = documents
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
      let extensionName = remoteURL.pathExtension.isEmpty ? "mp4" : remoteURL.pathExtension
      let filename = "\(safeCaptureId).\(extensionName)"
      fileDownloader = INSFileDownloader(cacheDir: cacheDirectory, cacheCategory: .default)
      notifyFlutter("onPreviewStatus", "Downloading video...")
      let started = fileDownloader?.downloadURL(
        remoteURL,
        outputDir: outputDirectory,
        rename: filename,
        progress: { [weak self] progress in
          self?.notifyFlutter("onPreviewStatus", "Downloading video \(Int(progress * 100))%")
        },
        completion: { [weak self] url, error in
          guard let self else { return }
          if let error {
            result(FlutterError(code: "VIDEO_DOWNLOAD_FAILED", message: error.localizedDescription, details: nil))
            return
          }
          self.lastLocalVideoPath = url.path
          self.notifyFlutter("onLastVideoReady", url.path)
          result(url.path)
        }
      ) ?? false

      if !started {
        result(FlutterError(code: "VIDEO_DOWNLOAD_BUSY", message: "The Insta360 downloader is already busy", details: nil))
      }
    } catch {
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
    guard lastVideoPath != nil else {
      result(FlutterError(code: "NO_VIDEO", message: "No recorded video URL found on the camera yet", details: nil))
      return
    }

    notifyFlutter("onPreviewStatus", "Preview is not implemented on iOS yet")
    result(true)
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
    heartbeatTimer = Timer.scheduledTimer(withTimeInterval: 0.5, repeats: true) { _ in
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
  private let offlineQueue = DispatchQueue(label: "sitewalk.orbslam3.ios.offline", qos: .userInitiated)
  private let offlineProcessor = Orbslam3OfflineProcessor()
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
    guard isTracking else {
      result(lastPayload())
      return
    }

    isTracking = false
    endedAt = Date().timeIntervalSince1970

    if source == "orbslam3_ios" {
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

  func cleanup() {
    isTracking = false
    session.pause()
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
    let fps = arguments?["fps"] as? Double ?? 10.0

    guard let videoPath, !videoPath.isEmpty else {
      let message = "ORB-SLAM3 iOS needs a local videoPath. Call downloadLastVideo after stopRecording or pass videoPath to stopTrajectorySession/processLocalOrbslam3Video."
      notifyFlutter("onTrajectoryError", message)
      result(FlutterError(code: "MISSING_VIDEO_PATH", message: message, details: nil))
      return
    }

    notifyFlutter("onTrajectoryPoint", ["status": "Processing video..."])
    offlineQueue.async { [weak self] in
      guard let self else { return }
      let payload: [AnyHashable: Any]?
      let processorError: NSError?
      do {
        payload = try self.offlineProcessor.processVideo(
          atPath: videoPath,
          captureId: localCaptureId,
          settings: settingsPath,
          vocabulary: vocabularyPath,
          fps: fps
        )
        processorError = nil
      } catch let error as NSError {
        payload = nil
        processorError = error
      }

      DispatchQueue.main.async {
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

  init(channel: FlutterMethodChannel) {
    self.channel = channel
  }

  func handle(_ call: FlutterMethodCall, result: @escaping FlutterResult) {
    switch call.method {
    case "connectCamera", "disconnectCamera", "takePicture", "startRecording", "stopRecording",
         "switchMode", "getCameraInfo", "previewLastVideo", "openLivePreview", "closeLivePreview",
         "getLastTrajectory", "exportLastTrajectory", "stopTrajectorySession", "downloadLastVideo":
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
      let fps = arguments?["fps"] as? Double ?? 10.0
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
