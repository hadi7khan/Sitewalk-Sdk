package com.example.sitewalk

import android.content.ContentValues
import android.content.Context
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
import com.google.ar.core.Config
import com.google.ar.core.Session
import com.google.ar.core.TrackingState
import io.flutter.plugin.common.MethodChannel
import org.json.JSONObject
import java.io.File
import java.io.OutputStreamWriter
import java.util.concurrent.atomic.AtomicBoolean

class TrajectoryController(private val context: Context) {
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

    fun setMethodChannel(channel: MethodChannel) {
        methodChannel = channel
    }

    fun start(arguments: Map<String, Any?>?, result: MethodChannel.Result) {
        if (isTracking.get()) {
            result.error("TRAJECTORY_ACTIVE", "A trajectory session is already running", null)
            return
        }

        val requestedSource = arguments?.get("source")?.toString()?.lowercase() ?: "arcore"
        activeSource = if (requestedSource == "xrslam") {
            notifyFlutter("onTrajectoryError", "XRSLAM is not bundled yet; falling back to ARCore")
            "arcore"
        } else {
            requestedSource
        }
        activeCaptureId = arguments?.get("captureId")?.toString() ?: System.currentTimeMillis().toString()
        startedAt = nowSeconds()
        endedAt = null
        lastExportPath = null
        points.clear()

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

    fun cleanup() {
        isTracking.set(false)
        workerHandler?.removeCallbacksAndMessages(null)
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
            "exportPath" to lastExportPath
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

    private fun safeCaptureId(): String {
        return (activeCaptureId ?: System.currentTimeMillis().toString())
            .replace(Regex("[^A-Za-z0-9._-]"), "_")
    }

    private fun nowSeconds(): Double {
        return System.currentTimeMillis() / 1000.0 +
            (SystemClock.elapsedRealtimeNanos() % 1_000_000L) / 1_000_000_000.0
    }

    private fun notifyFlutter(method: String, arguments: Any?) {
        mainHandler.post {
            methodChannel?.invokeMethod(method, arguments)
        }
    }
}
