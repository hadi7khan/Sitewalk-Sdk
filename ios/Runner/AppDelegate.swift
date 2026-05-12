import Flutter
import UIKit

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
    default:
      result(FlutterMethodNotImplemented)
    }
  }

  func cleanup() {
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
