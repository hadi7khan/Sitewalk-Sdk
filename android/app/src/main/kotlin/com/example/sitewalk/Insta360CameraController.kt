package com.example.sitewalk

import android.app.Activity
import android.app.Application
import android.content.ContentValues
import android.content.Context
import android.content.Intent
import android.net.ConnectivityManager
import android.net.Network
import android.net.NetworkCapabilities
import android.os.Build
import android.os.Environment
import android.os.Handler
import android.os.Looper
import android.util.Log
import com.arashivision.insta360.basecamera.camera.CameraManager
import com.arashivision.insta360.basecamera.camera.ICameraController
import com.arashivision.sdkcamera.InstaCameraSDK
import com.arashivision.sdkcamera.camera.InstaCameraManager
import com.arashivision.sdkcamera.camera.callback.ICameraChangedCallback
import com.arashivision.sdkcamera.camera.callback.ICaptureStatusListener
import com.arashivision.sdkcamera.camera.model.CaptureMode
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.export.ExportUtils
import com.arashivision.sdkmedia.export.ExportVideoParamsBuilder
import com.arashivision.sdkmedia.export.IExportCallback
import com.arashivision.sdkmedia.work.WorkWrapper
import io.flutter.plugin.common.MethodChannel
import java.io.File
import java.net.HttpURLConnection
import java.net.URL
import java.util.concurrent.CountDownLatch
import java.util.concurrent.TimeUnit
import java.util.concurrent.atomic.AtomicReference

class Insta360CameraController(private val context: Context) {
    
    private val TAG = "Insta360Controller"
    private var methodChannel: MethodChannel? = null
    private var isConnected = false
    private var isRecording = false
    private var isLivePreviewOpen = false
    private var suppressLivePreview = false
    private var boundWifiNetwork: Network? = null
    private var lastVideoPath: String? = null
    private var pendingStopResult: MethodChannel.Result? = null
    private val mainHandler = Handler(Looper.getMainLooper())
    private val cameraManager: InstaCameraManager by lazy { InstaCameraManager.getInstance() }
    
    fun setMethodChannel(channel: MethodChannel) {
        methodChannel = channel
    }

    fun setSuppressLivePreview(value: Boolean) {
        suppressLivePreview = value
        if (value) {
            closeLivePreview()
        }
    }
    
    init {
        val application = context.applicationContext as Application
        InstaCameraSDK.init(application)
        cameraManager.registerCameraChangedCallback(object : ICameraChangedCallback {
            override fun onCameraStatusChanged(enabled: Boolean, connectType: Int) {
                isConnected = enabled
                if (enabled) {
                    notifyFlutter("onCameraConnected", null)
                    updateCameraInfo()
                } else {
                    closeLivePreview()
                    notifyFlutter("onCameraDisconnected", null)
                }
            }

            override fun onCameraConnectError(errorCode: Int) {
                Log.e(TAG, "Camera connection error: $errorCode")
                notifyFlutter("onCameraConnectionError", errorCode)
            }

            override fun onCameraBatteryUpdate(batteryLevel: Int, isCharging: Boolean) {
                notifyFlutter("onBatteryUpdate", batteryLevel)
            }

            override fun onCameraSDCardStateChanged(isMounted: Boolean) {
                Log.d(TAG, "SD Card state: $isMounted")
            }
        })
    }
    
    fun connectCamera(result: MethodChannel.Result) {
        try {
            val wifiBound = bindProcessToWifi()
            if (!wifiBound) {
                result.error(
                    "WIFI_NOT_AVAILABLE",
                    "No active Wi-Fi network found. Connect to the camera Wi-Fi and turn off mobile data/VPN if Android keeps routing around it.",
                    null
                )
                return
            }

            // Open camera via WiFi or Bluetooth
            cameraManager.apply {
                // First try to open via WiFi
                openCamera(InstaCameraManager.CONNECT_TYPE_WIFI)
                
                // Or try Bluetooth if WiFi fails
                // openCamera(InstaCameraManager.CONNECT_TYPE_BLUETOOTH)
            }
            result.success(true)
        } catch (e: Exception) {
            Log.e(TAG, "Failed to connect camera", e)
            result.error("CONNECTION_FAILED", e.message, null)
        }
    }
    
    fun disconnectCamera(result: MethodChannel.Result) {
        try {
            cameraManager.closeCamera()
            unbindProcessNetwork()
            isConnected = false
            result.success(true)
        } catch (e: Exception) {
            Log.e(TAG, "Failed to disconnect camera", e)
            result.error("DISCONNECTION_FAILED", e.message, null)
        }
    }
    
    fun takePicture(result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }
        
        try {
            cameraManager.apply {
                // Set capture status listener
                setCaptureStatusListener(object : ICaptureStatusListener {
                    override fun onCaptureStarting() {
                        Log.d(TAG, "Capture starting")
                    }
                    
                    override fun onCaptureFinish(paths: Array<out String>?) {
                        Log.d(TAG, "Capture finished: ${paths?.joinToString()}")
                        result.success(true)
                    }

                    override fun onCaptureError(errorCode: Int) {
                        Log.e(TAG, "Capture failed: $errorCode")
                        result.error("CAPTURE_FAILED", "Failed to capture photo: $errorCode", null)
                    }
                })
                
                // Take picture
                startNormalCapture()
            }
        } catch (e: Exception) {
            Log.e(TAG, "Failed to take picture", e)
            result.error("CAPTURE_ERROR", e.message, null)
        }
    }
    
    fun startRecording(result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }
        
        if (isRecording) {
            result.error("ALREADY_RECORDING", "Recording is already in progress", null)
            return
        }
        
        try {
            Log.d(TAG, "Switching camera to video mode before recording")
            cameraManager.apply {
                setCaptureStatusListener(object : ICaptureStatusListener {
                    override fun onCaptureStarting() {
                        Log.d(TAG, "Recording starting")
                        isRecording = true
                        notifyFlutter("onRecordingStarted", null)
                        if (!suppressLivePreview) {
                            openLivePreview()
                        }
                    }

                    override fun onCaptureWorking() {
                        Log.d(TAG, "Recording working")
                        isRecording = true
                        notifyFlutter("onRecordingStarted", null)
                        if (!suppressLivePreview) {
                            openLivePreview()
                        }
                    }

                    override fun onCaptureTimeChanged(captureTime: Long) {
                        if (!isRecording) {
                            isRecording = true
                            notifyFlutter("onRecordingStarted", null)
                        }
                        notifyFlutter("onRecordingTimeChanged", captureTime)
                    }
                    
                    override fun onCaptureFinish(paths: Array<out String>?) {
                        Log.d(TAG, "Recording finished: ${paths?.joinToString()}")
                        isRecording = false
                        closeLivePreview()
                        lastVideoPath = paths?.lastOrNull()
                        notifyFlutter("onRecordingStopped", null)
                        notifyFlutter("onLastVideoReady", lastVideoPath)
                        pendingStopResult?.success(true)
                        pendingStopResult = null
                    }

                    override fun onCaptureError(errorCode: Int) {
                        Log.e(TAG, "Recording failed: $errorCode")
                        isRecording = false
                        isLivePreviewOpen = false
                        closeLivePreview()
                        notifyFlutter("onRecordingError", errorCode)
                        pendingStopResult?.error("STOP_RECORDING_ERROR", "Failed to stop recording: $errorCode", null)
                        pendingStopResult = null
                    }
                })

                setCaptureMode(CaptureMode.RECORD_NORMAL, object : ICameraController.ISetOptionsCallback {
                    override fun onSetOptionsResult(errorCode: Int) {
                        if (errorCode == 0) {
                            Log.d(TAG, "Video mode set, starting normal record")
                            startNormalRecordOnActiveCamera()
                        } else {
                            Log.e(TAG, "Failed to set video mode: $errorCode")
                            notifyFlutter("onRecordingError", errorCode)
                        }
                    }
                })
            }
            result.success(true)
        } catch (e: Exception) {
            Log.e(TAG, "Failed to start recording", e)
            result.error("RECORDING_ERROR", e.message, null)
        }
    }
    
    fun stopRecording(result: MethodChannel.Result) {
        if (!isRecording) {
            result.error("NOT_RECORDING", "No recording in progress", null)
            return
        }
        
        try {
            pendingStopResult = result
            CameraManager.getInstance().getPrimaryActiveCamera(false)?.stopNormalRecord(ByteArray(0))
                ?: cameraManager.stopNormalRecord()
            closeLivePreview()
        } catch (e: Exception) {
            pendingStopResult = null
            Log.e(TAG, "Failed to stop recording", e)
            result.error("STOP_RECORDING_ERROR", e.message, null)
        }
    }
    
    fun switchMode(mode: String?, result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }
        
        try {
            val captureMode = when (mode) {
                "Photo" -> CaptureMode.CAPTURE_NORMAL
                "Video" -> CaptureMode.RECORD_NORMAL
                "Timelapse" -> CaptureMode.TIMELAPSE
                else -> CaptureMode.CAPTURE_NORMAL
            }
            
            cameraManager.setCaptureMode(captureMode)
            result.success(true)
        } catch (e: Exception) {
            Log.e(TAG, "Failed to switch mode", e)
            result.error("MODE_SWITCH_ERROR", e.message, null)
        }
    }
    
    fun getCameraInfo(result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }
        
        try {
            val info = mutableMapOf<String, String>()
            
            cameraManager.apply {
                val batteryLevel = cameraCurrentBatteryLevel
                val freeSpace = cameraStorageFreeSpace
                
                info["battery"] = "$batteryLevel%"
                val freeGB = freeSpace / 1024.0 / 1024.0 / 1024.0
                info["storage"] = String.format("%.2f GB free", freeGB)
            }
            
            result.success(info)
        } catch (e: Exception) {
            Log.e(TAG, "Failed to get camera info", e)
            result.error("INFO_ERROR", e.message, null)
        }
    }

    fun previewLastVideo(result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }

        val videoUrl = findLatestVideoUrl()
        if (videoUrl == null) {
            result.error("NO_VIDEO", "No recorded video URL found on the camera yet", null)
            return
        }

        result.success(true)
        notifyFlutter("onPreviewStatus", "Downloading preview...")

        Thread {
            try {
                val previewFile = downloadVideoForPreview(videoUrl)
                openVideoFile(previewFile)
                notifyFlutter("onPreviewStatus", "Preview ready")
                exportStitchedVideoToDownloads(previewFile)
            } catch (e: Exception) {
                Log.e(TAG, "Failed to preview video", e)
                notifyFlutter("onPreviewError", e.message ?: "Failed to preview video")
            }
        }.start()
    }

    fun openLivePreview(result: MethodChannel.Result) {
        if (!isConnected) {
            result.error("NOT_CONNECTED", "Camera is not connected", null)
            return
        }

        openLivePreview()
        result.success(true)
    }

    fun closeLivePreview(result: MethodChannel.Result) {
        closeLivePreview()
        result.success(true)
    }

    fun prepareLastVideoForAnalysis(): File {
        val videoUrl = findLatestVideoUrl()
            ?: error("No recorded video URL found on the camera yet")

        if (!videoUrl.startsWith("http://") && !videoUrl.startsWith("https://")) {
            val localFile = File(videoUrl)
            if (localFile.exists()) {
                return localFile
            }
        }

        return downloadVideoForAnalysis(videoUrl)
    }
    
    private fun updateCameraInfo() {
        try {
            val batteryLevel = cameraManager.cameraCurrentBatteryLevel
            notifyFlutter("onBatteryUpdate", batteryLevel)
            
            val freeGB = cameraManager.cameraStorageFreeSpace / 1024.0 / 1024.0 / 1024.0
            notifyFlutter("onStorageUpdate", String.format("%.2f GB", freeGB))
        } catch (e: Exception) {
            Log.e(TAG, "Failed to update camera info", e)
        }
    }

    private fun notifyFlutter(method: String, arguments: Any?) {
        mainHandler.post {
            methodChannel?.invokeMethod(method, arguments)
        }
    }

    private fun startNormalRecordOnActiveCamera() {
        val activeCamera = CameraManager.getInstance().getPrimaryActiveCamera(false)

        if (activeCamera == null) {
            Log.e(TAG, "No active base camera found, falling back to InstaCameraManager.startNormalRecord")
            cameraManager.startNormalRecord()
            return
        }

        Log.d(
            TAG,
            "Record readiness: canRecord=${activeCamera.canRecord()}, " +
                "isIdle=${activeCamera.isIdle()}, " +
                "isCameraBusy=${activeCamera.isCameraBusy()}, " +
                "captureType=${activeCamera.captureType}, " +
                "captureStatus=${activeCamera.captureStatus}"
        )

        activeCamera.startNormalRecord()
    }

    private fun openLivePreview() {
        if (isLivePreviewOpen) {
            return
        }

        isLivePreviewOpen = true
        mainHandler.post {
            val intent = Intent(context, LiveCameraPreviewActivity::class.java).apply {
                if (context !is Activity) {
                    addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
                }
            }
            context.startActivity(intent)
        }
    }

    private fun closeLivePreview() {
        isLivePreviewOpen = false
        mainHandler.post {
            LiveCameraPreviewActivity.closeActivePreview()
        }
    }

    private fun findLatestVideoUrl(): String? {
        if (lastVideoPath != null) {
            val lastPath = lastVideoPath!!
            if (lastPath.startsWith("http://") || lastPath.startsWith("https://")) {
                Log.d(TAG, "Using last recorded video URL: $lastPath")
                return lastPath
            }

            if (lastPath.startsWith("/DCIM")) {
                val url = buildCameraUrl(lastPath)
                Log.d(TAG, "Using last recorded video path: $url")
                return url
            }
        }

        val urls = cameraManager.getAllUrlListIncludeRecording()
        Log.d(TAG, "Camera media urls: ${urls.joinToString()}")

        if (lastVideoPath != null) {
            val lastPathName = lastVideoPath!!.substringAfterLast("/")
            val exactMatch = urls.lastOrNull { it.contains(lastPathName, ignoreCase = true) }
            if (exactMatch != null) {
                return exactMatch
            }
        }

        return urls.lastOrNull {
            val lower = it.lowercase()
            lower.contains(".mp4") || lower.contains(".insv") || lower.contains(".mov")
        }?.let { urlOrPath ->
            if (urlOrPath.startsWith("http://") || urlOrPath.startsWith("https://")) {
                urlOrPath
            } else {
                buildCameraUrl(urlOrPath)
            }
        }
    }

    private fun buildCameraUrl(path: String): String {
        val prefix = cameraManager.cameraHttpPrefix.trimEnd('/')
        val normalizedPath = if (path.startsWith("/")) path else "/$path"
        return "$prefix$normalizedPath"
    }

    private fun downloadVideoForPreview(videoUrl: String): File {
        val previewDir = File(context.cacheDir, "previews")
        previewDir.mkdirs()

        val fileName = videoUrl.substringBefore("?").substringAfterLast("/").ifBlank {
            "insta360-preview.mp4"
        }
        val outputFile = File(previewDir, fileName)

        if (outputFile.exists() && outputFile.length() > 0L) {
            return outputFile
        }

        val connection = URL(videoUrl).openConnection() as HttpURLConnection
        connection.connectTimeout = 15000
        connection.readTimeout = 60000
        connection.inputStream.use { input ->
            outputFile.outputStream().use { output ->
                input.copyTo(output)
            }
        }
        connection.disconnect()

        return outputFile
    }

    private fun exportStitchedVideoToDownloads(sourceFile: File) {
        notifyFlutter("onPreviewStatus", "Exporting stitched 360 MP4...")

        val exportDir = File(context.cacheDir, "stitched-video-exports")
        exportDir.mkdirs()
        val outputFile = File(exportDir, stitchedExportFileName(sourceFile))
        if (outputFile.exists()) {
            outputFile.delete()
        }

        val exportId = AtomicReference<Int?>(null)
        val failure = AtomicReference<String?>(null)
        val latch = CountDownLatch(1)

        try {
            InstaMediaSDK.init(context.applicationContext as Application)
            val wrapper = WorkWrapper(sourceFile.absolutePath)
            wrapper.loadExtraData()

            val params = ExportVideoParamsBuilder()
                .setExportMode(ExportUtils.ExportMode.PANORAMA)
                .setTargetPath(outputFile.absolutePath)
                .setWidth(3840)
                .setHeight(1920)
                .setBitrate(50_000_000)
                .setFps(30)
                .setScreenRatio(2, 1)
                .setDynamicStitch(true)
                .setStabEnabled(true)

            ExportUtils.exportVideo(wrapper, params, object : IExportCallback {
                override fun onStart(id: Int) {
                    exportId.set(id)
                    Log.d(TAG, "Stitched MP4 export started: $id")
                }

                override fun onSuccess() {
                    latch.countDown()
                }

                override fun onFail(errorCode: Int, errorMsg: String) {
                    failure.set("Export failed ($errorCode): $errorMsg")
                    latch.countDown()
                }

                override fun onCancel() {
                    failure.set("Export cancelled")
                    latch.countDown()
                }

                override fun onProgress(progress: Float) {
                    val pct = (progress * 100).toInt().coerceIn(0, 100)
                    if (pct % 10 == 0) {
                        notifyFlutter("onPreviewStatus", "Exporting stitched 360 MP4... $pct%")
                    }
                }
            })

            if (!latch.await(30, TimeUnit.MINUTES)) {
                exportId.get()?.let { ExportUtils.stopExport(it) }
                error("Timed out while exporting stitched MP4")
            }

            failure.get()?.let { error(it) }
            check(outputFile.exists() && outputFile.length() > 0L) {
                "Stitched MP4 export produced an empty file"
            }

            val downloadsPath = publishMp4ToDownloads(outputFile)
            notifyFlutter("onPreviewStatus", "Stitched MP4 saved: $downloadsPath")
        } catch (error: Throwable) {
            Log.e(TAG, "Failed to export stitched MP4", error)
            notifyFlutter("onPreviewError", error.message ?: "Failed to export stitched MP4")
        }
    }

    private fun stitchedExportFileName(sourceFile: File): String {
        val base = sourceFile.nameWithoutExtension
            .ifBlank { "insta360-video" }
            .replace(Regex("[^A-Za-z0-9._-]"), "_")
        return "sitewalk-360-$base.mp4"
    }

    private fun publishMp4ToDownloads(sourceFile: File): String {
        return if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            publishMp4ToMediaStoreDownloads(sourceFile)
        } else {
            publishMp4ToLegacyDownloads(sourceFile)
        }
    }

    private fun publishMp4ToMediaStoreDownloads(sourceFile: File): String {
        val resolver = context.contentResolver
        val values = ContentValues().apply {
            put(android.provider.MediaStore.Downloads.DISPLAY_NAME, sourceFile.name)
            put(android.provider.MediaStore.Downloads.MIME_TYPE, "video/mp4")
            put(
                android.provider.MediaStore.Downloads.RELATIVE_PATH,
                "${Environment.DIRECTORY_DOWNLOADS}/Sitewalk"
            )
            put(android.provider.MediaStore.Downloads.IS_PENDING, 1)
        }

        val uri = resolver.insert(android.provider.MediaStore.Downloads.EXTERNAL_CONTENT_URI, values)
            ?: error("Unable to create Downloads video file")

        resolver.openOutputStream(uri)?.use { output ->
            sourceFile.inputStream().use { input ->
                input.copyTo(output)
            }
        } ?: error("Unable to open Downloads video file")

        values.clear()
        values.put(android.provider.MediaStore.Downloads.IS_PENDING, 0)
        resolver.update(uri, values, null, null)
        return "Downloads/Sitewalk/${sourceFile.name}"
    }

    @Suppress("DEPRECATION")
    private fun publishMp4ToLegacyDownloads(sourceFile: File): String {
        val directory = File(
            Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOWNLOADS),
            "Sitewalk"
        )
        directory.mkdirs()
        val target = File(directory, sourceFile.name)
        sourceFile.copyTo(target, overwrite = true)
        return target.absolutePath
    }

    private fun downloadVideoForAnalysis(videoUrl: String): File {
        val analysisDir = File(context.cacheDir, "trajectory-analysis")
        analysisDir.mkdirs()

        val fileName = videoUrl.substringBefore("?").substringAfterLast("/").ifBlank {
            "insta360-slam-source.insv"
        }
        val outputFile = File(analysisDir, fileName)

        if (outputFile.exists() && outputFile.length() > 0L) {
            return outputFile
        }

        val connection = URL(videoUrl).openConnection() as HttpURLConnection
        connection.connectTimeout = 15000
        connection.readTimeout = 120000
        connection.inputStream.use { input ->
            outputFile.outputStream().use { output ->
                input.copyTo(output)
            }
        }
        connection.disconnect()

        return outputFile
    }

    private fun openVideoFile(file: File) {
        val intent = Intent(context, PanoramaVideoPreviewActivity::class.java).apply {
            putExtra(PanoramaVideoPreviewActivity.EXTRA_VIDEO_PATH, file.absolutePath)
            if (context !is Activity) {
                addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
            }
        }
        mainHandler.post {
            context.startActivity(intent)
        }
    }
    
    fun cleanup() {
        try {
            if (isRecording) {
                cameraManager.stopNormalRecord()
            }
            closeLivePreview()
            if (isConnected) {
                cameraManager.closeCamera()
            }
            unbindProcessNetwork()
        } catch (e: Exception) {
            Log.e(TAG, "Error during cleanup", e)
        }
    }

    private fun bindProcessToWifi(): Boolean {
        val connectivityManager =
            context.getSystemService(Context.CONNECTIVITY_SERVICE) as ConnectivityManager

        val wifiNetwork = connectivityManager.allNetworks.firstOrNull { network ->
            val capabilities = connectivityManager.getNetworkCapabilities(network)
            capabilities?.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) == true
        }

        if (wifiNetwork == null) {
            Log.e(TAG, "No Wi-Fi network available for camera connection")
            notifyFlutter("onCameraConnectionStatus", "No Wi-Fi network available")
            return false
        }

        val bound = connectivityManager.bindProcessToNetwork(wifiNetwork)
        if (bound) {
            boundWifiNetwork = wifiNetwork
            Log.d(TAG, "Bound app process to Wi-Fi network for camera connection")
            notifyFlutter("onCameraConnectionStatus", "Using Wi-Fi network for camera connection")
        } else {
            Log.e(TAG, "Failed to bind app process to Wi-Fi network")
            notifyFlutter("onCameraConnectionStatus", "Failed to use Wi-Fi network")
        }

        return bound
    }

    private fun unbindProcessNetwork() {
        if (boundWifiNetwork == null) {
            return
        }

        val connectivityManager =
            context.getSystemService(Context.CONNECTIVITY_SERVICE) as ConnectivityManager
        connectivityManager.bindProcessToNetwork(null)
        boundWifiNetwork = null
        Log.d(TAG, "Cleared app process network binding")
    }
}
