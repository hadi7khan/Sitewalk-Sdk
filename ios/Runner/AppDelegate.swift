import Flutter
import UIKit
import ARKit

#if canImport(INSCameraSDK)
import INSCameraSDK
import INSCameraServiceSDK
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
  private var heartbeatTimer: Timer?
  private var connectionPollTimer: Timer?
  private var connectionDeadline: Date?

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
      trajectoryController.stop(result)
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
      self.notifyFlutter("onRecordingStopped", nil)
      self.notifyFlutter("onLastVideoReady", self.lastVideoPath)
      result(true)
    }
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
  private var isTracking = false
  private var captureId: String?
  private var source = "arkit"
  private var startedAt: Double?
  private var endedAt: Double?
  private var lastSampleAt: TimeInterval = 0
  private var points: [[String: Double]] = []
  private var exportPath: String?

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
    guard ARWorldTrackingConfiguration.isSupported else {
      result(FlutterError(code: "ARKIT_UNAVAILABLE", message: "ARKit world tracking is not supported on this device", details: nil))
      return
    }

    let requestedSource = (arguments?["source"] as? String)?.lowercased() ?? "arkit"
    if requestedSource == "xrslam" {
      notifyFlutter("onTrajectoryError", "XRSLAM is not bundled yet; falling back to ARKit")
      source = "arkit"
    } else {
      source = requestedSource
    }

    captureId = arguments?["captureId"] as? String ?? "\(Int(Date().timeIntervalSince1970))"
    startedAt = Date().timeIntervalSince1970
    endedAt = nil
    exportPath = nil
    lastSampleAt = 0
    points.removeAll()
    isTracking = true

    let configuration = ARWorldTrackingConfiguration()
    configuration.planeDetection = []
    configuration.worldAlignment = .gravity
    session.run(configuration, options: [.resetTracking, .removeExistingAnchors])
    notifyFlutter("onTrajectoryStarted", [
      "captureId": captureId as Any,
      "source": source,
      "startedAt": startedAt as Any
    ])
    result(true)
  }

  func stop(_ result: @escaping FlutterResult) {
    guard isTracking else {
      result(lastPayload())
      return
    }

    isTracking = false
    endedAt = Date().timeIntervalSince1970
    session.pause()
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

  func session(_ session: ARSession, didUpdate frame: ARFrame) {
    guard isTracking else { return }
    guard frame.camera.trackingState.isTracking else { return }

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
    [
      "captureId": captureId ?? "",
      "source": source,
      "startedAt": startedAt ?? 0,
      "endedAt": endedAt ?? 0,
      "trajectory": points,
      "coordinates": normalizedCoordinates(points),
      "exportPath": exportPath ?? ""
    ]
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
         "switchMode", "getCameraInfo", "previewLastVideo", "openLivePreview", "closeLivePreview":
      result(FlutterError(
        code: "INSTA360_SDK_MISSING",
        message: "Copy the Insta360 iOS .xcframework files into ios/Insta360SDK/Frameworks, then run pod install.",
        details: nil
      ))
    default:
      result(FlutterMethodNotImplemented)
    }
  }

  func cleanup() {}
}
#endif
