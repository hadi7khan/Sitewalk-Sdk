package com.example.sitewalk


import android.Manifest
import android.content.pm.PackageManager
import android.os.Build
import android.os.Bundle
import androidx.core.app.ActivityCompat
import androidx.core.content.ContextCompat
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine
import io.flutter.plugin.common.MethodChannel

class MainActivity: FlutterActivity() {
    private val CHANNEL = "com.example.sitewalk/camera"
    private lateinit var cameraController: Insta360CameraController
    private lateinit var trajectoryController: TrajectoryController
    private val PERMISSION_REQUEST_CODE = 100
    private var pendingConnectResult: MethodChannel.Result? = null
    
    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)
        
        cameraController = Insta360CameraController(this)
        trajectoryController = TrajectoryController(this) {
            cameraController.prepareLastVideoForAnalysis()
        }
        
        MethodChannel(flutterEngine.dartExecutor.binaryMessenger, CHANNEL).setMethodCallHandler { call, result ->
            when (call.method) {
                "connectCamera" -> {
                    if (checkPermissions()) {
                        cameraController.connectCamera(result)
                    } else {
                        if (pendingConnectResult != null) {
                            result.error("PERMISSION_IN_PROGRESS", "Permission request already in progress", null)
                        } else {
                            pendingConnectResult = result
                            requestPermissions()
                        }
                    }
                }
                "disconnectCamera" -> {
                    cameraController.disconnectCamera(result)
                }
                "takePicture" -> {
                    cameraController.takePicture(result)
                }
                "startRecording" -> {
                    cameraController.startRecording(result)
                }
                "stopRecording" -> {
                    cameraController.stopRecording(result)
                }
                "downloadLastVideo" -> {
                    try {
                        val videoFile = cameraController.prepareLastVideoForAnalysis()
                        result.success(videoFile.absolutePath)
                    } catch (error: Throwable) {
                        result.error("VIDEO_DOWNLOAD_FAILED", error.message, null)
                    }
                }
                "switchMode" -> {
                    val mode = call.argument<String>("mode")
                    cameraController.switchMode(mode, result)
                }
                "getCameraInfo" -> {
                    cameraController.getCameraInfo(result)
                }
                "previewLastVideo" -> {
                    cameraController.previewLastVideo(result)
                }
                "openLivePreview" -> {
                    cameraController.openLivePreview(result)
                }
                "closeLivePreview" -> {
                    cameraController.closeLivePreview(result)
                }
                "startLiveSlamSession" -> {
                    val arguments = call.arguments as? Map<String, Any?> ?: emptyMap()
                    val mergedArguments = arguments + ("source" to "insta360_live")
                    cameraController.setSuppressLivePreview(true)
                    trajectoryController.start(mergedArguments, result)
                }
                "stopLiveSlamSession" -> {
                    cameraController.setSuppressLivePreview(false)
                    trajectoryController.stop(result)
                }
                "startTrajectorySession" -> {
                    val arguments = call.arguments as? Map<String, Any?>
                    cameraController.setSuppressLivePreview(true)
                    trajectoryController.start(arguments, result)
                }
                "stopTrajectorySession" -> {
                    cameraController.setSuppressLivePreview(false)
                    trajectoryController.stop(result)
                }
                "getLastTrajectory" -> {
                    trajectoryController.getLastTrajectory(result)
                }
                "exportLastTrajectory" -> {
                    trajectoryController.exportLastTrajectory(result)
                }
                "shareLastCapture" -> {
                    trajectoryController.shareLastCapture(result)
                }
                else -> {
                    result.notImplemented()
                }
            }
        }
        
        cameraController.setMethodChannel(
            MethodChannel(flutterEngine.dartExecutor.binaryMessenger, CHANNEL)
        )
        trajectoryController.setMethodChannel(
            MethodChannel(flutterEngine.dartExecutor.binaryMessenger, CHANNEL)
        )
    }
    
    private fun checkPermissions(): Boolean {
        return requiredPermissions().all {
            ContextCompat.checkSelfPermission(this, it) == PackageManager.PERMISSION_GRANTED
        }
    }
    
    private fun requestPermissions() {
        ActivityCompat.requestPermissions(this, requiredPermissions(), PERMISSION_REQUEST_CODE)
    }

    private fun requiredPermissions(): Array<String> {
        val permissions = mutableListOf(
            Manifest.permission.CAMERA,
            Manifest.permission.ACCESS_FINE_LOCATION
        )

        if (Build.VERSION.SDK_INT <= Build.VERSION_CODES.P) {
            permissions += Manifest.permission.WRITE_EXTERNAL_STORAGE
        }

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            permissions += Manifest.permission.BLUETOOTH_CONNECT
            permissions += Manifest.permission.BLUETOOTH_SCAN
        }

        return permissions.toTypedArray()
    }

    override fun onRequestPermissionsResult(
        requestCode: Int,
        permissions: Array<out String>,
        grantResults: IntArray
    ) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults)

        if (requestCode != PERMISSION_REQUEST_CODE) {
            return
        }

        val result = pendingConnectResult ?: return
        pendingConnectResult = null

        if (grantResults.isNotEmpty() && checkPermissions()) {
            cameraController.connectCamera(result)
        } else {
            result.error("PERMISSION_DENIED", "Camera, Bluetooth, and location permissions are required", null)
        }
    }
    
    override fun onDestroy() {
        super.onDestroy()
        trajectoryController.cleanup()
        cameraController.cleanup()
    }
}
