package com.example.sitewalk

import android.app.Activity
import android.content.ContentValues
import android.content.Context
import android.content.Intent
import android.app.Application
import android.net.Uri
import android.opengl.EGL14
import android.opengl.EGLConfig
import android.opengl.EGLContext
import android.opengl.EGLDisplay
import android.opengl.EGLSurface
import android.opengl.GLES11Ext
import android.opengl.GLES20
import android.os.Build
import android.os.Environment
import android.os.Handler
import android.os.HandlerThread
import android.os.SystemClock
import android.util.Log
import com.arashivision.algorithm.AlgoMonoSequenceStabilizerUtil
import com.arashivision.algorithm.AlgoMonoSequenceStabilizerUtil.GetPoseInfoOffline
import com.google.ar.core.Config
import com.google.ar.core.Session
import com.google.ar.core.TrackingState
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.work.WorkWrapper
import androidx.core.content.FileProvider
import io.flutter.plugin.common.MethodChannel
import org.json.JSONObject
import java.io.File
import java.io.OutputStreamWriter
import kotlin.math.abs
import kotlin.math.cos
import kotlin.math.PI
import kotlin.math.round
import kotlin.math.sqrt
import kotlin.math.sin
import java.util.concurrent.atomic.AtomicBoolean

class TrajectoryController(
    private val context: Context,
    private val videoProvider: (() -> File)? = null
) {
    private val tag = "TrajectoryController"
    private val mainHandler = Handler(context.mainLooper)
    private var methodChannel: MethodChannel? = null
    private var workerThread: HandlerThread? = null
    private var workerHandler: Handler? = null
    private var arSession: Session? = null
    private var eglDisplay: EGLDisplay? = null
    private var eglContext: EGLContext? = null
    private var eglSurface: EGLSurface? = null
    private var cameraTextureId: Int = 0
    private var activeCaptureId: String? = null
    private var activeSource: String = "arcore"
    private var startedAt: Double? = null
    private var endedAt: Double? = null
    private val isTracking = AtomicBoolean(false)
    private val points = mutableListOf<Map<String, Double>>()
    private var lastExportPath: String? = null
    private var lastMetadata: Map<String, Any?> = emptyMap()
    private var liveSlamPayload: Map<String, Any?>? = null


    fun setMethodChannel(channel: MethodChannel) {
        methodChannel = channel
    }

    fun start(arguments: Map<String, Any?>?, result: MethodChannel.Result) {
        if (isTracking.get()) {
            result.error("TRAJECTORY_ACTIVE", "A trajectory session is already running", null)
            return
        }

        val requestedSource = arguments?.get("source")?.toString()?.lowercase() ?: "arcore"
        activeCaptureId = arguments?.get("captureId")?.toString() ?: System.currentTimeMillis().toString()
        startedAt = nowSeconds()
        endedAt = null
        lastExportPath = null
        lastMetadata = emptyMap()
        points.clear()

        if (requestedSource == "xrslam") {
            result.error(
                "XRSLAM_REMOVED",
                "The experimental XRSLAM path has been removed. Use source=orbslam3 for the native ORB-SLAM3 scaffold.",
                null
            )
            return
        }

        // ── Native ORB-SLAM3 analysis ────────────────────────────────────────
        // Records normally, then on stop() will feed the recorded Insta360 video
        // into a native ORB-SLAM3 adapter once the Android build is packaged.
        if (requestedSource == "orbslam3") {
            val unavailableReason = nativeOrbslam3UnavailableReason()
            if (unavailableReason != null) {
                result.error("ORBSLAM3_UNAVAILABLE", unavailableReason, null)
                return
            }

            activeSource = "orbslam3"
            workerThread = HandlerThread("sitewalk-orbslam3-analysis").apply { start() }
            workerHandler = Handler(workerThread!!.looper)
            isTracking.set(true)
            notifyFlutter(
                "onTrajectoryStarted",
                mapOf("captureId" to activeCaptureId, "source" to activeSource, "startedAt" to startedAt)
            )
            result.success(true)
            return
        }

        activeSource = requestedSource

        if (activeSource == "insta360_live") {
            liveSlamPayload = null
            val captureId = activeCaptureId ?: System.currentTimeMillis().toString()
            workerThread = HandlerThread("sitewalk-live-slam-start").apply { start() }
            workerHandler = Handler(workerThread!!.looper)
            workerHandler?.post {
                val started = try {
                    LiveSlamSession.start(context, captureId, ::notifyFlutter)
                } catch (error: Throwable) {
                    Log.e(tag, "Failed to start live SLAM session", error)
                    false
                }
                workerThread?.quitSafely()
                workerThread = null
                workerHandler = null

                if (!started) {
                    mainHandler.post {
                        result.error("LIVE_SLAM_UNAVAILABLE", "Unable to start the live ORB-SLAM3 session", null)
                    }
                    return@post
                }

                isTracking.set(true)
                mainHandler.post {
                    val intent = Intent(context, LiveCameraPreviewActivity::class.java).apply {
                        if (context !is Activity) addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
                    }
                    context.startActivity(intent)
                    result.success(true)
                }
            }
            return
        }

        if (activeSource == "insta360_slam") {
            workerThread = HandlerThread("sitewalk-insta360-slam").apply { start() }
            workerHandler = Handler(workerThread!!.looper)
            isTracking.set(true)
            notifyFlutter(
                "onTrajectoryStarted",
                mapOf("captureId" to activeCaptureId, "source" to activeSource, "startedAt" to startedAt)
            )
            result.success(true)
            return
        }

        workerThread = HandlerThread("sitewalk-trajectory").apply { start() }
        workerHandler = Handler(workerThread!!.looper)
        workerHandler?.post {
            try {
                setupGlContext()
                setupArCoreSession()
                isTracking.set(true)
                notifyFlutter(
                    "onTrajectoryStarted",
                    mapOf("captureId" to activeCaptureId, "source" to activeSource, "startedAt" to startedAt)
                )
                mainHandler.post { result.success(true) }
                scheduleSample()
            } catch (error: Exception) {
                Log.e(tag, "Unable to start ARCore trajectory session", error)
                cleanupSession()
                mainHandler.post {
                    result.error("ARCORE_UNAVAILABLE", error.message ?: "ARCore is unavailable", null)
                }
            }
        }
    }

    fun stop(result: MethodChannel.Result) {
        if (!isTracking.get()) {
            result.success(lastPayload())
            return
        }

        isTracking.set(false)
        endedAt = nowSeconds()

        // ── ORB-SLAM3 stop: run offline video analysis ───────────────────────
        if (activeSource == "orbslam3") {
            notifyFlutter("onTrajectoryPoint", mapOf("status" to "Running ORB-SLAM3 on video..."))
            workerHandler?.post {
                try {
                    runOrbslam3Analysis()
                    val payload = lastPayload()
                    exportPayload(payload)
                    val exportedPayload = lastPayload()
                    notifyFlutter("onTrajectoryStopped", exportedPayload)
                    mainHandler.post { result.success(exportedPayload) }
                } catch (error: Throwable) {
                    Log.e(tag, "ORB-SLAM3 analysis failed", error)
                    val message = error.message ?: "ORB-SLAM3 analysis failed"
                    notifyFlutter("onTrajectoryError", message)
                    mainHandler.post { result.error("ORBSLAM3_FAILED", message, null) }
                } finally {
                    workerThread?.quitSafely()
                    workerThread = null
                    workerHandler = null
                }
            }
            return
        }

        if (activeSource == "insta360_live") {
            notifyFlutter("onTrajectoryPoint", mapOf("status" to "Finishing live SLAM walk..."))
            val stopThread = HandlerThread("sitewalk-live-slam-stop").apply { start() }
            Handler(stopThread.looper).post {
                try {
                    val payload = LiveSlamSession.stop()
                    liveSlamPayload = payload
                    mainHandler.post { LiveCameraPreviewActivity.closeActivePreview() }
                    val exportedPayload = lastPayload()
                    exportPayload(exportedPayload)
                    val finalPayload = lastPayload()
                    notifyFlutter("onTrajectoryStopped", finalPayload)
                    mainHandler.post { result.success(finalPayload) }
                } catch (error: Throwable) {
                    Log.e(tag, "Live SLAM stop failed", error)
                    val message = error.message ?: "Live SLAM stop failed"
                    notifyFlutter("onTrajectoryError", message)
                    mainHandler.post { result.error("LIVE_SLAM_FAILED", message, null) }
                } finally {
                    stopThread.quitSafely()
                }
            }
            return
        }

        if (activeSource == "insta360_slam") {
            notifyFlutter("onTrajectoryPoint", mapOf("status" to "Analyzing Insta360 SLAM..."))
            workerHandler?.post {
                try {
                    runInsta360SlamAnalysis()
                    val payload = lastPayload()
                    exportPayload(payload)
                    val exportedPayload = lastPayload()
                    notifyFlutter("onTrajectoryStopped", exportedPayload)
                    mainHandler.post { result.success(exportedPayload) }
                } catch (error: Throwable) {
                    Log.e(tag, "Insta360 SLAM analysis failed", error)
                    val message = error.message ?: "Insta360 SLAM analysis failed"
                    notifyFlutter("onTrajectoryError", message)
                    mainHandler.post {
                        result.error("INSTA360_SLAM_FAILED", message, null)
                    }
                } finally {
                    workerThread?.quitSafely()
                    workerThread = null
                    workerHandler = null
                }
            }
            return
        }

        workerHandler?.removeCallbacksAndMessages(null)
        cleanupSession()
        val payload = lastPayload()
        exportPayload(payload)
        notifyFlutter("onTrajectoryStopped", payload)
        result.success(payload)
    }

    fun getLastTrajectory(result: MethodChannel.Result) {
        val payload = lastPayload()
        if ((payload["trajectory"] as List<*>).isEmpty()) {
            result.error("NO_TRAJECTORY", "No trajectory has been captured yet", null)
            return
        }
        result.success(payload)
    }

    fun exportLastTrajectory(result: MethodChannel.Result) {
        val payload = lastPayload()
        if ((payload["trajectory"] as List<*>).isEmpty()) {
            result.error("NO_TRAJECTORY", "No trajectory has been captured yet", null)
            return
        }
        exportPayload(payload)
        result.success(lastPayload())
    }

    fun shareLastCapture(result: MethodChannel.Result) {
        val payload = lastPayload()
        if ((payload["trajectory"] as List<*>).isNotEmpty()) {
            exportPayload(payload)
        }

        val shareUris = mutableListOf<Uri>()
        lastExportPath?.let { path ->
            uriForSharePath(path)?.let { shareUris += it }
        }

        val metadataVideoPath = lastMetadata["videoPath"]?.toString()
        val fallbackVideoPath = if (metadataVideoPath.isNullOrBlank()) {
            try {
                videoProvider?.invoke()?.absolutePath
            } catch (error: Throwable) {
                Log.e(tag, "Unable to prepare fallback video for sharing", error)
                null
            }
        } else {
            null
        }
        val shareVideoPath = metadataVideoPath ?: fallbackVideoPath
        shareVideoPath
            ?.takeIf { it.isNotBlank() }
            ?.let { File(it) }
            ?.takeIf { it.exists() && it.length() > 0L }
            ?.let { shareUris += fileUriForShare(it) }

        if (shareUris.isEmpty()) {
            result.error("NO_EXPORT_FILES", "No trajectory JSON or downloaded video file was found", null)
            return
        }

        val shareIntent = Intent(Intent.ACTION_SEND_MULTIPLE).apply {
            type = if (shareUris.size == 1 && shareVideoPath != null) "video/*" else "*/*"
            putParcelableArrayListExtra(Intent.EXTRA_STREAM, ArrayList(shareUris))
            addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)
        }
        val chooser = Intent.createChooser(shareIntent, "Share Capture").apply {
            if (context !is android.app.Activity) {
                addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
            }
        }
        context.startActivity(chooser)
        result.success(lastPayload())
    }

    fun cleanup() {
        isTracking.set(false)
        workerHandler?.removeCallbacksAndMessages(null)
        if (LiveSlamSession.isActive()) {
            LiveSlamSession.stop()
        }
        cleanupSession()
    }

    private fun scheduleSample() {
        workerHandler?.postDelayed({
            sampleOnce()
            if (isTracking.get()) {
                scheduleSample()
            }
        }, 250)
    }

    private fun sampleOnce() {
        val session = arSession ?: return
        try {
            val frame = session.update()
            if (frame.camera.trackingState != TrackingState.TRACKING) {
                return
            }

            val pose = frame.camera.pose
            val point = mapOf(
                "tx" to pose.tx().toDouble(),
                "ty" to pose.ty().toDouble(),
                "tz" to pose.tz().toDouble(),
                "qx" to pose.qx().toDouble(),
                "qy" to pose.qy().toDouble(),
                "qz" to pose.qz().toDouble(),
                "qw" to pose.qw().toDouble(),
                "timestamp" to nowSeconds()
            )
            synchronized(points) {
                points += point
            }
            notifyFlutter("onTrajectoryPoint", point)
        } catch (error: Exception) {
            Log.e(tag, "ARCore trajectory sampling failed", error)
            notifyFlutter("onTrajectoryError", error.message ?: "ARCore sampling failed")
        }
    }

    private fun nativeOrbslam3UnavailableReason(): String? {
        val engine = Orbslam3Engine()
        return try {
            if (engine.isAvailable()) {
                null
            } else {
                engine.backendStatus()
            }
        } finally {
            engine.destroy()
        }
    }

    private fun runOrbslam3Analysis() {
        val provider  = videoProvider ?: error("No video provider configured")
        val videoFile = provider()
        check(videoFile.exists() && videoFile.length() > 0L) {
            "Recorded video is missing or empty: ${videoFile.absolutePath}"
        }
        lastMetadata = mapOf(
            "videoPath" to videoFile.absolutePath,
            "poseCount" to 0,
            "engine" to "Native ORB-SLAM3"
        )

        val analyzer = NativeOrbslam3VideoAnalyzer(context) { progress ->
            notifyFlutter("onTrajectoryPoint", mapOf("status" to progress))
        }
        val poses = analyzer.analyze(videoFile)

        synchronized(points) {
            points.clear()
            points += poses
        }
        lastMetadata = mapOf(
            "videoPath"   to videoFile.absolutePath,
            "poseCount"   to poses.size,
            "engine"      to "Native ORB-SLAM3"
        )
    }

    private fun runInsta360SlamAnalysis() {
        val provider = videoProvider ?: error("No Insta360 video provider is configured")
        val videoFile = provider()
        check(videoFile.exists() && videoFile.length() > 0L) {
            "Recorded video is missing or empty: ${videoFile.absolutePath}"
        }

        InstaMediaSDK.init(context.applicationContext as Application)

        val wrapper = WorkWrapper(videoFile.absolutePath)
        wrapper.loadExtraData()

        val option = GetPoseInfoOffline().apply {
            url = videoFile.absolutePath
            offset = ""
            mediaFileSize = videoFile.length()
            startTimeMs = 0.0
            endTimeMs = wrapper.getDurationInMs().toDouble().coerceAtLeast(0.0)
            firstTimestampMs = wrapper.getFirstFrameTimeOffset().toDouble()
            savePoseFile = File(context.cacheDir, "sitewalk-slam-${safeCaptureId()}.json").absolutePath
            debugPath = File(context.cacheDir, "sitewalk-slam-debug-${safeCaptureId()}").absolutePath
        }

        val poses = try {
            AlgoMonoSequenceStabilizerUtil.getSlamPoseInfo(option)
        } catch (error: UnsatisfiedLinkError) {
            if (error.message?.contains("nativeGetSlamPoseInfo") == true) {
                null
            } else {
                throw error
            }
        } ?: emptyArray()

        if (poses.isEmpty()) {
            buildGyroProxyTrajectory(
                wrapper = wrapper,
                videoFile = videoFile,
                reason = "Native Insta360 SLAM pose extraction is not packaged in this Android SDK build"
            )
            return
        }

        val converted = poses.mapNotNull { pose ->
            val translation = pose.t ?: return@mapNotNull null
            if (translation.size < 3) {
                return@mapNotNull null
            }
            val rotation = pose.r
            val quaternion = if (rotation != null && rotation.size >= 9) {
                quaternionFromRotationMatrix(rotation)
            } else {
                doubleArrayOf(0.0, 0.0, 0.0, 1.0)
            }
            mapOf(
                "tx" to translation[0],
                "ty" to translation[1],
                "tz" to translation[2],
                "qx" to quaternion[0],
                "qy" to quaternion[1],
                "qz" to quaternion[2],
                "qw" to quaternion[3],
                "timestamp" to ((startedAt ?: 0.0) + pose.timestampS)
            )
        }
        check(converted.isNotEmpty()) { "Insta360 SLAM poses did not contain usable translation data" }

        synchronized(points) {
            points.clear()
            points += converted
        }
        lastMetadata = mapOf(
            "videoPath" to videoFile.absolutePath,
            "poseCount" to converted.size,
            "engine" to "Insta360 Android SDK offline SLAM",
            "durationMs" to wrapper.getDurationInMs(),
            "firstFrameTimeOffsetMs" to wrapper.getFirstFrameTimeOffset()
        )
    }

    private fun buildGyroProxyTrajectory(
        wrapper: WorkWrapper,
        videoFile: File,
        reason: String
    ) {
        val gyroSamples = wrapper.getGyroInfo() ?: emptyArray()
        check(gyroSamples.isNotEmpty()) {
            "Insta360 video metadata loaded, but no SLAM poses or gyro samples were available"
        }

        var heading = 0.0
        var x = 0.0
        var z = 0.0
        var turnAccum = 0.0
        var wasTurning = false
        var lastTimestampMs = gyroSamples.first().timestamp.toDouble()
        val yawAxis = dominantGyroAxis(gyroSamples)
        val yawDeadband = 0.08
        val turnThreshold = 0.35
        val straightWalkingSpeed = 1.0

        val converted = gyroSamples.mapIndexed { index, gyro ->
            val timestampMs = gyro.timestamp.toDouble()
            val dt = if (index == 0) {
                0.0
            } else {
                ((timestampMs - lastTimestampMs) / 1000.0).coerceIn(0.0, 0.25)
            }
            lastTimestampMs = timestampMs

            val rawYawRate = when (yawAxis) {
                0 -> gyro.rotation_x
                1 -> gyro.rotation_y
                else -> gyro.rotation_z
            }
            val yawRate = if (abs(rawYawRate) < yawDeadband) 0.0 else rawYawRate
            val isTurning = abs(yawRate) > turnThreshold

            if (isTurning) {
                heading += yawRate * dt
                turnAccum += yawRate * dt
            } else {
                if (wasTurning && abs(turnAccum) > PI / 5.0) {
                    heading = snapToRightAngle(heading)
                }
                turnAccum = 0.0
            }
            wasTurning = isTurning

            val step = if (isTurning) 0.0 else straightWalkingSpeed * dt
            x += cos(heading) * step
            z += sin(heading) * step

            mapOf(
                "tx" to x,
                "ty" to 0.0,
                "tz" to z,
                "qx" to 0.0,
                "qy" to 0.0,
                "qz" to sin(heading / 2.0),
                "qw" to cos(heading / 2.0),
                "timestamp" to ((startedAt ?: 0.0) + (timestampMs - gyroSamples.first().timestamp) / 1000.0)
            )
        }

        synchronized(points) {
            points.clear()
            points += converted
        }

        activeSource = "insta360_gyro_proxy"
        lastMetadata = mapOf(
            "videoPath" to videoFile.absolutePath,
            "poseCount" to converted.size,
            "engine" to "Insta360 gyro metadata proxy",
            "fallbackFrom" to "insta360_slam",
            "fallbackReason" to reason,
            "warning" to "This is a turn-aware camera-motion proxy, not true SLAM translation",
            "proxyModel" to "deadbanded gyro heading with straight-walk segments and right-angle turn snapping",
            "gyroYawAxis" to yawAxis,
            "durationMs" to wrapper.getDurationInMs(),
            "firstFrameTimeOffsetMs" to wrapper.getFirstFrameTimeOffset()
        )
    }

    private fun dominantGyroAxis(gyroSamples: Array<com.arashivision.insta360.basemedia.asset.GyroInfo>): Int {
        var x = 0.0
        var y = 0.0
        var z = 0.0
        gyroSamples.forEach {
            x += abs(it.rotation_x)
            y += abs(it.rotation_y)
            z += abs(it.rotation_z)
        }

        return if (x >= y && x >= z) {
            0
        } else if (y >= z) {
            1
        } else {
            2
        }
    }

    private fun snapToRightAngle(heading: Double): Double {
        val quarterTurn = PI / 2.0
        return round(heading / quarterTurn) * quarterTurn
    }

    private fun cleanupSession() {
        try {
            arSession?.pause()
            arSession?.close()
        } catch (error: Exception) {
            Log.e(tag, "Failed to close ARCore session", error)
        }
        arSession = null
        cleanupGlContext()
        workerThread?.quitSafely()
        workerThread = null
        workerHandler = null
    }

    private fun setupArCoreSession() {
        val session = Session(context)
        val config = Config(session).apply {
            updateMode = Config.UpdateMode.LATEST_CAMERA_IMAGE
            planeFindingMode = Config.PlaneFindingMode.DISABLED
            lightEstimationMode = Config.LightEstimationMode.DISABLED
            focusMode = Config.FocusMode.AUTO
        }
        session.configure(config)
        session.setCameraTextureName(cameraTextureId)
        session.resume()
        arSession = session
    }

    private fun setupGlContext() {
        val display = EGL14.eglGetDisplay(EGL14.EGL_DEFAULT_DISPLAY)
        check(display != EGL14.EGL_NO_DISPLAY) { "Unable to get EGL display" }

        val version = IntArray(2)
        check(EGL14.eglInitialize(display, version, 0, version, 1)) { "Unable to initialize EGL" }

        val configAttributes = intArrayOf(
            EGL14.EGL_RENDERABLE_TYPE, EGL14.EGL_OPENGL_ES2_BIT,
            EGL14.EGL_RED_SIZE, 8,
            EGL14.EGL_GREEN_SIZE, 8,
            EGL14.EGL_BLUE_SIZE, 8,
            EGL14.EGL_NONE
        )
        val configs = arrayOfNulls<EGLConfig>(1)
        val configCount = IntArray(1)
        check(EGL14.eglChooseConfig(display, configAttributes, 0, configs, 0, 1, configCount, 0)) {
            "Unable to choose EGL config"
        }
        val config = configs[0] ?: error("EGL config is missing")

        val contextAttributes = intArrayOf(EGL14.EGL_CONTEXT_CLIENT_VERSION, 2, EGL14.EGL_NONE)
        val context = EGL14.eglCreateContext(display, config, EGL14.EGL_NO_CONTEXT, contextAttributes, 0)
        check(context != EGL14.EGL_NO_CONTEXT) { "Unable to create EGL context" }

        val surfaceAttributes = intArrayOf(EGL14.EGL_WIDTH, 1, EGL14.EGL_HEIGHT, 1, EGL14.EGL_NONE)
        val surface = EGL14.eglCreatePbufferSurface(display, config, surfaceAttributes, 0)
        check(surface != EGL14.EGL_NO_SURFACE) { "Unable to create EGL surface" }
        check(EGL14.eglMakeCurrent(display, surface, surface, context)) { "Unable to bind EGL context" }

        val textures = IntArray(1)
        GLES20.glGenTextures(1, textures, 0)
        cameraTextureId = textures[0]
        GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, cameraTextureId)
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MIN_FILTER, GLES20.GL_LINEAR)
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MAG_FILTER, GLES20.GL_LINEAR)

        eglDisplay = display
        eglContext = context
        eglSurface = surface
    }

    private fun cleanupGlContext() {
        val display = eglDisplay ?: return
        if (cameraTextureId != 0) {
            GLES20.glDeleteTextures(1, intArrayOf(cameraTextureId), 0)
            cameraTextureId = 0
        }
        EGL14.eglMakeCurrent(display, EGL14.EGL_NO_SURFACE, EGL14.EGL_NO_SURFACE, EGL14.EGL_NO_CONTEXT)
        eglSurface?.let { EGL14.eglDestroySurface(display, it) }
        eglContext?.let { EGL14.eglDestroyContext(display, it) }
        EGL14.eglTerminate(display)
        eglDisplay = null
        eglContext = null
        eglSurface = null
    }

    private fun lastPayload(): MutableMap<String, Any?> {
        if (activeSource == "insta360_live") {
            liveSlamPayload?.let { payload ->
                return HashMap(payload).apply { this["exportPath"] = lastExportPath }
            }
        }

        val snapshot = synchronized(points) {
            points.map { HashMap(it) }
        }
        return mutableMapOf(
            "captureId" to activeCaptureId,
            "source" to activeSource,
            "startedAt" to startedAt,
            "endedAt" to endedAt,
            "trajectory" to snapshot,
            "coordinates" to normalizedCoordinates(snapshot),
            "exportPath" to lastExportPath,
            "metadata" to lastMetadata
        )
    }

    private fun normalizedCoordinates(snapshot: List<Map<String, Double>>): List<Map<String, Double>> {
        if (snapshot.isEmpty()) {
            return emptyList()
        }

        val xs = snapshot.map { it["tx"] ?: 0.0 }
        val ys = snapshot.map { it["tz"] ?: 0.0 }
        val minX = xs.minOrNull() ?: 0.0
        val maxX = xs.maxOrNull() ?: minX
        val minY = ys.minOrNull() ?: 0.0
        val maxY = ys.maxOrNull() ?: minY
        val span = maxOf(maxX - minX, maxY - minY, 0.001)

        return snapshot.map {
            mapOf(
                "x" to (((it["tx"] ?: 0.0) - minX) / span).coerceIn(0.0, 1.0),
                "y" to (1.0 - (((it["tz"] ?: 0.0) - minY) / span)).coerceIn(0.0, 1.0)
            )
        }
    }

    private fun exportPayload(payload: Map<String, Any?>) {
        val fileName = "sitewalk-trajectory-${safeCaptureId()}.json"
        val json = JSONObject(payload).toString(2)

        lastExportPath = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            exportToMediaStoreDownloads(fileName, json)
        } else {
            exportToLegacyDownloads(fileName, json)
        }
    }

    private fun exportToMediaStoreDownloads(fileName: String, json: String): String {
        val resolver = context.contentResolver
        val values = ContentValues().apply {
            put(android.provider.MediaStore.Downloads.DISPLAY_NAME, fileName)
            put(android.provider.MediaStore.Downloads.MIME_TYPE, "application/json")
            put(
                android.provider.MediaStore.Downloads.RELATIVE_PATH,
                "${Environment.DIRECTORY_DOWNLOADS}/Sitewalk"
            )
            put(android.provider.MediaStore.Downloads.IS_PENDING, 1)
        }

        val uri = resolver.insert(android.provider.MediaStore.Downloads.EXTERNAL_CONTENT_URI, values)
            ?: error("Unable to create Downloads file")

        resolver.openOutputStream(uri)?.use { output ->
            OutputStreamWriter(output).use { writer ->
                writer.write(json)
            }
        } ?: error("Unable to open Downloads file")

        values.clear()
        values.put(android.provider.MediaStore.Downloads.IS_PENDING, 0)
        resolver.update(uri, values, null, null)
        return uri.toString()
    }

    @Suppress("DEPRECATION")
    private fun exportToLegacyDownloads(fileName: String, json: String): String {
        val directory = File(
            Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOWNLOADS),
            "Sitewalk"
        )
        directory.mkdirs()
        val file = File(directory, fileName)
        file.writeText(json)
        return file.absolutePath
    }

    private fun uriForSharePath(path: String): Uri? {
        if (path.startsWith("content://")) {
            return Uri.parse(path)
        }

        val file = File(path)
        return if (file.exists()) fileUriForShare(file) else null
    }

    private fun fileUriForShare(file: File): Uri {
        return FileProvider.getUriForFile(
            context,
            "${context.packageName}.fileprovider",
            file
        )
    }

    private fun safeCaptureId(): String {
        return (activeCaptureId ?: System.currentTimeMillis().toString())
            .replace(Regex("[^A-Za-z0-9._-]"), "_")
    }

    private fun nowSeconds(): Double {
        return System.currentTimeMillis() / 1000.0 +
            (SystemClock.elapsedRealtimeNanos() % 1_000_000L) / 1_000_000_000.0
    }

    private fun quaternionFromRotationMatrix(matrix: DoubleArray): DoubleArray {
        val m00 = matrix[0]
        val m01 = matrix[1]
        val m02 = matrix[2]
        val m10 = matrix[3]
        val m11 = matrix[4]
        val m12 = matrix[5]
        val m20 = matrix[6]
        val m21 = matrix[7]
        val m22 = matrix[8]
        val trace = m00 + m11 + m22

        return if (trace > 0.0) {
            val s = sqrt(trace + 1.0) * 2.0
            doubleArrayOf(
                (m21 - m12) / s,
                (m02 - m20) / s,
                (m10 - m01) / s,
                0.25 * s
            )
        } else if (m00 > m11 && m00 > m22) {
            val s = sqrt(1.0 + m00 - m11 - m22) * 2.0
            doubleArrayOf(
                0.25 * s,
                (m01 + m10) / s,
                (m02 + m20) / s,
                (m21 - m12) / s
            )
        } else if (m11 > m22) {
            val s = sqrt(1.0 + m11 - m00 - m22) * 2.0
            doubleArrayOf(
                (m01 + m10) / s,
                0.25 * s,
                (m12 + m21) / s,
                (m02 - m20) / s
            )
        } else {
            val s = sqrt(1.0 + m22 - m00 - m11) * 2.0
            doubleArrayOf(
                (m02 + m20) / s,
                (m12 + m21) / s,
                0.25 * s,
                (m10 - m01) / s
            )
        }
    }

    private fun notifyFlutter(method: String, arguments: Any?) {
        mainHandler.post {
            methodChannel?.invokeMethod(method, arguments)
        }
    }
}
