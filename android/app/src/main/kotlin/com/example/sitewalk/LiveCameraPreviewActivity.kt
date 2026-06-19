package com.example.sitewalk

import android.app.Activity
import android.graphics.Bitmap
import android.graphics.Color
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.util.Log
import android.view.Gravity
import android.view.ViewGroup
import android.view.WindowManager
import android.widget.Button
import android.widget.FrameLayout
import android.widget.LinearLayout
import android.widget.ProgressBar
import android.widget.TextView
import android.widget.Toast
import androidx.activity.ComponentActivity
import com.arashivision.sdkcamera.camera.InstaCameraManager
import com.arashivision.sdkcamera.camera.callback.IPreviewStatusListener
import com.arashivision.insta360.basecamera.camera.ICameraController
import com.arashivision.sdkcamera.camera.preview.PreviewParamsBuilder
import com.arashivision.sdkcamera.camera.model.CaptureMode
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.params.RenderModel
import com.arashivision.sdkmedia.player.capture.CaptureParamsBuilderV2
import com.arashivision.sdkmedia.player.capture.InstaCapturePlayerView
import com.arashivision.sdkmedia.player.config.InstaStabType
import com.arashivision.sdkmedia.player.listener.PlayerViewListener
import com.arashivision.insta360.basemedia.ui.player.capture.IMediaFrameCallback
import com.arashivision.graphicpath.insmedia.common.MediaFrame
import com.arashivision.onestream.pipeline.ICameraPreviewPipeline
import org.opencv.core.Core
import org.opencv.core.CvType
import org.opencv.core.Mat
import org.opencv.imgproc.Imgproc
import java.io.File
import java.io.FileOutputStream
import java.lang.ref.WeakReference
import java.util.concurrent.ConcurrentLinkedQueue

class LiveCameraPreviewActivity : ComponentActivity(), IPreviewStatusListener {
    private lateinit var playerView: InstaCapturePlayerView
    private lateinit var statusText: TextView
    private lateinit var progressBar: ProgressBar
    private val cameraManager = InstaCameraManager.getInstance()
    private val mainHandler = Handler(Looper.getMainLooper())
    private var previewOpened = false
    private var stopRecordingOnClose = false
    private var didReceiveFirstDecodedFrame = false
    private var didRenderFirstFrame = false
    private var triedRecordPreviewFallback = false
    private var blackPreviewFallbackRunnable: Runnable? = null
    private var liveFramePipeline: LivePreviewFramePipeline? = null
    private var slamExtractorRunning = false
    private var didLogSlamFrameSize = false
    private var didLogMediaFrameLayout = false
    private var inactiveExtractorLogCount = 0
    private var slamExtractFailureLogCount = 0
    private var extractorFrameCount = 0
    private var extractorFirstFrameNs = 0L
    private var remapX: Mat? = null
    private var remapY: Mat? = null
    private val pendingStitchedCaptures = ConcurrentLinkedQueue<PendingStitchedCapture>()

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        activeActivity = WeakReference(this)
        stopRecordingOnClose = intent.getBooleanExtra(EXTRA_STOP_RECORDING_ON_CLOSE, false)

        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
        InstaMediaSDK.init(application)

        val root = FrameLayout(this).apply {
            setBackgroundColor(Color.BLACK)
        }

        playerView = InstaCapturePlayerView(this).apply {
            setLifecycle(lifecycle)
            setKeepScreenOn(true)
            setPlayerViewListener(object : PlayerViewListener {
                override fun onLoadingStatusChanged(isLoading: Boolean) {
                    showLoading(isLoading, if (isLoading) "Loading live preview..." else null)
                }

                override fun onLoadingFinish() {
                    Log.d(TAG, "Capture player loading finished")
                    installLiveFramePipeline()
                    showLoading(false, null)
                }

                override fun onFirstFrameRender() {
                    didRenderFirstFrame = true
                    cancelBlackPreviewFallback()
                    showLoading(false, null)
                    installLiveFramePipeline()
                }

                override fun onFail(errorCode: Int, errorMsg: String?) {
                    Log.e(TAG, "Preview player failed: $errorCode $errorMsg")
                    showLoading(false, null)
                    Toast.makeText(
                        this@LiveCameraPreviewActivity,
                        errorMsg ?: "Unable to render live preview",
                        Toast.LENGTH_LONG
                    ).show()
                }
            })
        }

        root.addView(
            playerView,
            FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT
            )
        )
        root.addView(buildLoadingView())
        root.addView(buildControls())
        setContentView(root)

        openPreviewStream()
    }

    override fun onDestroy() {
        activeActivity?.clear()
        activeActivity = null
        cancelBlackPreviewFallback()
        if (stopRecordingOnClose) {
            stopRecording()
        }

        // Release pipeline and drain captures on the main thread (instant).
        liveFramePipeline?.release()
        liveFramePipeline = null
        val wasExtractorRunning = slamExtractorRunning
        slamExtractorRunning = false
        while (true) { pendingStitchedCaptures.poll()?.onSaved(null) ?: break }

        // Camera teardown can block for several seconds:
        //   - stopExtractMediaFrame: may wait for an in-flight frame callback
        //   - closePreviewStream: WiFi round-trip to the camera
        // Run those sequentially on a background thread to keep onDestroy() fast.
        // Destroy the SDK view back on the main thread; its native surface teardown is
        // not thread-safe.
        cameraManager.setPreviewStatusChangedListener(null)
        val playerRef = playerView
        val wasOpened = previewOpened
        Thread {
            if (wasExtractorRunning) {
                try { playerRef.stopExtractMediaFrame() } catch (_: Throwable) {}
            }
            try {
                if (wasOpened || cameraManager.previewStatus != InstaCameraManager.PREVIEW_STATUS_IDLE) {
                    cameraManager.closePreviewStream()
                }
            } catch (error: Exception) {
                Log.e(TAG, "Failed to close preview stream", error)
            }
            mainHandler.post {
                try {
                    playerRef.setKeepScreenOn(false)
                    playerRef.destroy()
                } catch (error: Exception) {
                    Log.e(TAG, "Failed to destroy player", error)
                }
            }
        }.apply { name = "preview-teardown" }.start()
        super.onDestroy()
    }

    private fun installLiveFramePipeline() {
        if (liveFramePipeline != null || !LiveSlamSession.isActive()) {
            return
        }

        val delegate = playerView.pipeline as? ICameraPreviewPipeline
        if (delegate == null) {
            Log.e(TAG, "Preview pipeline is not an ICameraPreviewPipeline: ${playerView.pipeline}")
            LiveSlamSession.notifyStatus("Live preview pipeline unavailable")
            return
        }

        liveFramePipeline = LivePreviewFramePipeline(delegate) { previewProbeContext() }
        cameraManager.setPipeline(liveFramePipeline)
        Log.i(TAG, "installed live preview frame pipeline")
        LiveSlamSession.notifyStatus("Live preview frame pipeline installed")
        startSlamExtractor()
    }

    private fun uninstallLiveFramePipeline() {
        liveFramePipeline?.release()
        liveFramePipeline = null
        stopSlamExtractor(drainPending = true)
    }

    override fun onOpening() {
        Log.d(TAG, "Preview stream opening")
        showLoading(true, "Opening camera preview...")
    }

    override fun onOpened() {
        Log.d(TAG, "Preview stream opened")
        previewOpened = true
        mainHandler.post {
            cameraManager.setStreamEncode()
            playerView.prepare(createPreviewParams())
            playerView.play()
            scheduleBlackPreviewFallback()
        }
    }

    override fun onIdle() {
        Log.d(TAG, "Preview stream idle")
        previewOpened = false
        mainHandler.post {
            showLoading(false, null)
        }
    }

    override fun onError() {
        Log.e(TAG, "Preview stream error")
        mainHandler.post {
            showLoading(false, null)
            Toast.makeText(this, "Live preview stream failed", Toast.LENGTH_LONG).show()
        }
    }

    private fun openPreviewStream() {
        showLoading(true, "Opening camera preview...")
        cameraManager.setPreviewStatusChangedListener(this)

        try {
            cameraManager.setCaptureMode(CaptureMode.RECORD_NORMAL, object : ICameraController.ISetOptionsCallback {
                override fun onSetOptionsResult(errorCode: Int) {
                    if (errorCode != 0) {
                        Log.e(TAG, "Failed to set record mode before live preview: $errorCode")
                        LiveSlamSession.notifyStatus("Unable to switch camera to video preview mode")
                        mainHandler.post {
                            showLoading(false, null)
                            Toast.makeText(
                                this@LiveCameraPreviewActivity,
                                "Unable to switch camera to video preview mode",
                                Toast.LENGTH_LONG
                            ).show()
                            finish()
                        }
                        return
                    }

                    mainHandler.post {
                        try {
                            cameraManager.startPreviewStream(buildPreviewParams(useRecordPreview = true))
                        } catch (error: Exception) {
                            Log.e(TAG, "Failed to open record preview stream", error)
                            Toast.makeText(
                                this@LiveCameraPreviewActivity,
                                error.message ?: "Unable to open live preview",
                                Toast.LENGTH_LONG
                            ).show()
                            finish()
                        }
                    }
                }
            })
        } catch (error: Exception) {
            Log.e(TAG, "Failed to open record preview stream", error)
            Toast.makeText(
                this,
                error.message ?: "Unable to open live preview",
                Toast.LENGTH_LONG
            ).show()
            finish()
        }
    }

    private fun createPreviewParams(): CaptureParamsBuilderV2 {
        val streamResolution = cameraManager.curFirstStreamResolution
        val width = streamResolution?.width ?: DEFAULT_PREVIEW_WIDTH
        val height = streamResolution?.height ?: DEFAULT_PREVIEW_HEIGHT
        val fps = streamResolution?.fps ?: DEFAULT_PREVIEW_FPS

        return CaptureParamsBuilderV2()
            .setWidth(width)
            .setHeight(height)
            .setFps(fps)
            .setRenderModel(RenderModel.PLANE_STITCH)
            .setScreenRatio(2, 1)
            .setGestureEnabled(true)
            .setImageFusionEnabled(true)
            .setStabType(InstaStabType.STAB_TYPE_AUTO)
            .setStabCacheFrameNum(3)
    }

    private fun buildPreviewParams(useRecordPreview: Boolean): PreviewParamsBuilder {
        val previewType = if (useRecordPreview) {
            InstaCameraManager.PREVIEW_TYPE_RECORD
        } else {
            InstaCameraManager.PREVIEW_TYPE_NORMAL
        }

        return PreviewParamsBuilder()
            .setPreviewType(previewType)
            .setAudioEnabled(false)
    }

    private fun previewProbeContext(): String {
        return try {
            val params = cameraManager.previewParams
            val resolution = cameraManager.curFirstStreamResolution
            val secondResolution = params?.secondStream
            listOf(
                "previewNum=${params?.previewNum}",
                "previewStatus=${cameraManager.previewStatus}",
                "encode=${cameraManager.videoEncodeType}",
                "h265=${cameraManager.isH265StreamEncode}",
                "dualSensor=${cameraManager.isCameraDualSensorMode}",
                "singleSensor=${cameraManager.isCameraSingleSensorMode}",
                "sensorMode=${cameraManager.currentSensorMode}",
                "focusSensor=${cameraManager.currentFocusSensor}",
                "firstRes=${resolution?.width}x${resolution?.height}@${resolution?.fps}",
                "secondRes=${secondResolution?.width}x${secondResolution?.height}@${secondResolution?.fps}",
            ).joinToString(" ")
        } catch (error: Throwable) {
            "contextError=${error.message ?: error.javaClass.simpleName}"
        }
    }

    private fun previewTypeName(previewType: Int?): String = when (previewType) {
        InstaCameraManager.PREVIEW_TYPE_NORMAL -> "NORMAL"
        InstaCameraManager.PREVIEW_TYPE_RECORD -> "RECORD"
        InstaCameraManager.PREVIEW_TYPE_LIVE -> "LIVE"
        null -> "null"
        else -> previewType.toString()
    }

    private fun scheduleBlackPreviewFallback() {
        cancelBlackPreviewFallback()
        blackPreviewFallbackRunnable = Runnable {
            if (didRenderFirstFrame || didReceiveFirstDecodedFrame || triedRecordPreviewFallback || isFinishing || isDestroyed) {
                return@Runnable
            }

            triedRecordPreviewFallback = true
            showLoading(true, "Reopening live preview...")
            LiveSlamSession.notifyStatus("Reopening live preview stream...")
            try {
                uninstallLiveFramePipeline()
                cameraManager.closePreviewStream()
                cameraManager.startPreviewStream(buildPreviewParams(useRecordPreview = false))
            } catch (error: Exception) {
                Log.e(TAG, "Failed to reopen preview stream", error)
                showLoading(false, null)
                LiveSlamSession.notifyStatus("Live preview reopen failed")
            }
        }
        mainHandler.postDelayed(blackPreviewFallbackRunnable!!, BLACK_PREVIEW_TIMEOUT_MS)
    }

    private fun cancelBlackPreviewFallback() {
        blackPreviewFallbackRunnable?.let { mainHandler.removeCallbacks(it) }
        blackPreviewFallbackRunnable = null
    }

    private fun buildLoadingView(): LinearLayout {
        progressBar = ProgressBar(this)
        statusText = TextView(this).apply {
            setTextColor(Color.WHITE)
            textSize = 16f
            text = "Opening camera preview..."
        }

        val loadingView = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setBackgroundColor(0x66000000)
            addView(progressBar)
            addView(
                statusText,
                LinearLayout.LayoutParams(
                    ViewGroup.LayoutParams.WRAP_CONTENT,
                    ViewGroup.LayoutParams.WRAP_CONTENT
                ).apply {
                    topMargin = 16
                }
            )
        }

        loadingView.layoutParams = FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT,
            ViewGroup.LayoutParams.MATCH_PARENT
        )
        return loadingView
    }

    private fun buildControls(): LinearLayout {
        val controls = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER
            setPadding(16, 16, 16, 16)
            setBackgroundColor(0x66000000)
        }

        val closeButton = Button(this).apply {
            text = "Close"
            setOnClickListener { finish() }
        }

        val stopButton = Button(this).apply {
            text = "Stop"
            setOnClickListener {
                stopRecording()
                finish()
            }
        }

        controls.addView(closeButton)
        controls.addView(stopButton)

        controls.layoutParams = FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.WRAP_CONTENT,
            ViewGroup.LayoutParams.WRAP_CONTENT
        ).apply {
            gravity = Gravity.TOP or Gravity.END
        }

        return controls
    }

    private fun showLoading(isLoading: Boolean, message: String?) {
        mainHandler.post {
            progressBar.visibility = if (isLoading) ProgressBar.VISIBLE else ProgressBar.GONE
            statusText.visibility = if (isLoading) TextView.VISIBLE else TextView.GONE
            if (message != null) {
                statusText.text = message
            }
        }
    }

    private fun stopRecording() {
        try {
            cameraManager.stopNormalRecord()
        } catch (error: Exception) {
            Log.e(TAG, "Failed to stop recording from preview", error)
            Toast.makeText(this, "Unable to stop recording", Toast.LENGTH_LONG).show()
        }
    }

    private fun capturePreviewFrame(
        file: File,
        timestampSeconds: Double,
        onSaved: (Map<String, Any?>?) -> Unit,
    ) {
        pendingStitchedCaptures += PendingStitchedCapture(file, timestampSeconds, onSaved)
        if (!slamExtractorRunning) {
            mainHandler.post { startSlamExtractor() }
        }
    }

    private fun startSlamExtractor() {
        if (slamExtractorRunning || !LiveSlamSession.isActive() || playerView.isLoading) {
            return
        }

        val started = try {
            playerView.startExtractMediaFrame(
                STITCHED_FRAME_WIDTH,
                STITCHED_FRAME_HEIGHT,
                SLAM_FRAME_FPS,
                STITCHED_FRAME_BITRATE,
                object : IMediaFrameCallback {
                    override fun onMediaFrame(frame: MediaFrame) {
                        handleSlamAndImageFrame(frame)
                    }
                },
            )
        } catch (error: Throwable) {
            Log.e(TAG, "Failed to start SLAM frame extractor", error)
            false
        }

        slamExtractorRunning = started
        if (started) {
            extractorFrameCount = 0
            extractorFirstFrameNs = 0L
            didLogSlamFrameSize = false
            didLogMediaFrameLayout = false
            inactiveExtractorLogCount = 0
            slamExtractFailureLogCount = 0
            remapX?.release(); remapX = null
            remapY?.release(); remapY = null
            Log.i(TAG, "started SLAM frame extractor at ${SLAM_FRAME_FPS}fps ${STITCHED_FRAME_WIDTH}x${STITCHED_FRAME_HEIGHT}")
            LiveSlamSession.notifyStatus("SLAM frame extractor started")
        } else {
            Log.w(TAG, "SLAM frame extractor unavailable")
            LiveSlamSession.notifyStatus("SLAM frame extractor unavailable")
        }
    }

    private fun stopSlamExtractor(drainPending: Boolean) {
        try {
            if (slamExtractorRunning) {
                playerView.stopExtractMediaFrame()
            }
        } catch (error: Throwable) {
            Log.e(TAG, "Failed to stop SLAM frame extractor", error)
        } finally {
            slamExtractorRunning = false
            if (drainPending) {
                while (true) {
                    val pending = pendingStitchedCaptures.poll() ?: break
                    pending.onSaved(null)
                }
            }
        }
    }

    private fun handleSlamAndImageFrame(frame: MediaFrame) {
        val now = System.nanoTime()
        if (extractorFirstFrameNs == 0L) extractorFirstFrameNs = now
        val n = ++extractorFrameCount
        if (n % 10 == 0) {
            val elapsedS = (now - extractorFirstFrameNs) / 1e9
            Log.i(TAG, "extractor: $n frames in %.1fs = %.2f fps".format(elapsedS, n / elapsedS))
        }

        val slamActive = LiveSlamSession.isActive()
        if (!didLogMediaFrameLayout || n % 120 == 0) {
            didLogMediaFrameLayout = true
            Log.i(TAG, "mediaFrame[$n]: active=$slamActive ${describeMediaFrame(frame)}")
        }

        // Feed every SLAM_SKIP_FRAMES-th frame to ORB-SLAM3 (SDK ignores the requested fps
        // and delivers at ~30fps; throttle here so SLAM gets ~5fps and has time to process
        // each frame before the next arrives).
        if (n % SLAM_SKIP_FRAMES == 1) {
            if (!slamActive) {
                if (inactiveExtractorLogCount < 5) {
                    inactiveExtractorLogCount++
                    Log.w(TAG, "skipping SLAM feed because session is inactive at extractor frame $n")
                }
            } else {
                val gray = extractSlamFrame(frame)
                if (gray == null) {
                    // extractSlamFrame logs the concrete rejection reason for the first few failures.
                } else {
                    LiveSlamSession.feedSlamFrame(
                        gray = gray,
                        sourceWidth = frame.width,
                        sourceHeight = frame.height,
                        isDualFisheye = false,
                    )
                    gray.release()
                }
            }
        }

        // Service any pending image capture using the same frame.
        val pending = pendingStitchedCaptures.poll() ?: return
        val snapshot = try {
            copyMediaFrame(frame, pending)
        } catch (error: Throwable) {
            Log.e(TAG, "Failed to copy stitched media frame", error)
            null
        }
        if (snapshot == null) {
            pending.onSaved(null)
            return
        }
        Thread {
            val sample = try {
                saveMediaFrameSnapshot(snapshot)
            } catch (error: Throwable) {
                Log.e(TAG, "Failed to save stitched media frame", error)
                null
            }
            pending.onSaved(sample)
        }.start()
    }

    // Converts the equirectangular decoded frame to a 640×640 synthetic equidistant-fisheye
    // grayscale image, matching the KannalaBrandt8 calibration in
    // insta360_x5_equirect_kb8.yaml (160° total FOV).
    //
    // Wider FOV than a pinhole crop keeps more features in view across a turn, reducing how
    // often ORB-SLAM3 loses tracking long enough to reset to a new (coordinate-incompatible)
    // map mid-walk.
    private fun extractSlamFrame(frame: MediaFrame): Mat? {
        val width = frame.width.takeIf { it > 0 }
            ?: return logSlamExtractReject("invalid width ${frame.width}", frame)
        val height = frame.height.takeIf { it > 0 }
            ?: return logSlamExtractReject("invalid height ${frame.height}", frame)
        val planes = frame.planes
            ?: return logSlamExtractReject("missing planes", frame)
        val lines = frame.lineSizes ?: IntArray(0)
        val plane = planes.firstOrNull()
            ?: return logSlamExtractReject("empty planes", frame)
        val lineSize = lines.firstOrNull()?.takeIf { it > 0 } ?: (width * 4)
        val isYuv420 = planes.size >= 3 &&
            lineSize >= width &&
            plane.capacity() >= lineSize.toLong() * height &&
            (lines.getOrNull(1) ?: 0) >= width / 2 &&
            (lines.getOrNull(2) ?: 0) >= width / 2
        val isRgba = lineSize >= width * 4 &&
            plane.capacity() >= lineSize.toLong() * height
        if (!isYuv420 && !isRgba) {
            return logSlamExtractReject(
                "unsupported pixel layout lineSize=$lineSize rgbaRow=${width * 4} yRow=$width required=${lineSize.toLong() * height}",
                frame,
            )
        }

        if (!didLogSlamFrameSize) {
            didLogSlamFrameSize = true
            val format = if (isYuv420) "YUV420/Y-plane" else "RGBA"
            Log.i(TAG, "SLAM: equirect ${width}x${height} $format → fisheye ${SLAM_INPUT_SIZE}x${SLAM_INPUT_SIZE} (${SLAM_FISHEYE_FOV_DEG}° FOV)")
        }

        ensureRemapTables(width, height)

        val grayBytes = ByteArray(width * height)
        val src = plane.duplicate()
        if (isYuv420) {
            for (row in 0 until height) {
                src.position(row * lineSize)
                src.get(grayBytes, row * width, width)
            }
        } else {
            val rowBuf = ByteArray(width * 4)
            for (row in 0 until height) {
                src.position(row * lineSize)
                src.get(rowBuf, 0, width * 4)
                val base = row * width
                for (col in 0 until width) {
                    val p = col * 4
                    val r = rowBuf[p].toInt() and 0xFF
                    val g = rowBuf[p + 1].toInt() and 0xFF
                    val b = rowBuf[p + 2].toInt() and 0xFF
                    grayBytes[base + col] = ((77 * r + 150 * g + 29 * b) ushr 8).toByte()
                }
            }
        }
        val equirect = Mat(height, width, CvType.CV_8UC1).apply { put(0, 0, grayBytes) }
        val fisheye = Mat()
        Imgproc.remap(equirect, fisheye, remapX!!, remapY!!, Imgproc.INTER_LINEAR, Core.BORDER_REPLICATE)
        equirect.release()
        return fisheye
    }

    private fun logSlamExtractReject(reason: String, frame: MediaFrame): Mat? {
        if (slamExtractFailureLogCount < 12) {
            slamExtractFailureLogCount++
            Log.w(TAG, "rejecting SLAM media frame: $reason; ${describeMediaFrame(frame)}")
        }
        return null
    }

    private fun describeMediaFrame(frame: MediaFrame): String {
        val planes = frame.planes
        val lineSizes = frame.lineSizes
        val capacities = planes
            ?.mapIndexed { index, plane -> "$index:${plane?.capacity() ?: "null"}" }
            ?.joinToString(prefix = "[", postfix = "]")
            ?: "null"
        val lines = lineSizes
            ?.joinToString(prefix = "[", postfix = "]")
            ?: "null"
        return "size=${frame.width}x${frame.height} pixelFormat=${frame.pixelFormat} " +
            "planes=${planes?.size ?: 0} lineSizes=$lines capacities=$capacities"
    }

    // Precomputes the equirect→synthetic-equidistant-fisheye remap tables (computed once per
    // source resolution), matching insta360_x5_equirect_kb8.yaml (KannalaBrandt8, k1-k4=0).
    //
    // For each output pixel (u,v):
    //   r   = sqrt((u-cx)² + (v-cy)²)
    //   θ   = r / f_fisheye          (equidistant model: r = f·θ)
    //   ψ   = atan2(v-cy, u-cx)
    //   dir = (sin(θ)·cos(ψ), sin(θ)·sin(ψ), cos(θ))   ← unit sphere direction
    //   lon = atan2(dir.x, dir.z)    ← equirect longitude
    //   lat = asin(dir.y)            ← equirect latitude
    //   src = ((lon/π + 0.5)·W, (0.5 - lat/π)·H)
    private fun ensureRemapTables(srcWidth: Int, srcHeight: Int) {
        if (remapX != null) return
        val out = SLAM_INPUT_SIZE
        val halfFovRad = Math.toRadians(SLAM_FISHEYE_FOV_DEG / 2.0)
        val fFisheye = (out / 2.0) / halfFovRad
        val cx = out / 2.0
        val cy = out / 2.0
        val xArr = FloatArray(out * out)
        val yArr = FloatArray(out * out)
        for (v in 0 until out) {
            for (u in 0 until out) {
                val r = Math.sqrt((u - cx) * (u - cx) + (v - cy) * (v - cy))
                val theta = r / fFisheye
                val psi = Math.atan2(v - cy, u - cx)
                val sinTheta = Math.sin(theta)
                val dx = sinTheta * Math.cos(psi)
                val dy = sinTheta * Math.sin(psi)
                val dz = Math.cos(theta)
                val lon = Math.atan2(dx, dz)        // -π..π, 0 = forward
                val lat = Math.asin(dy.coerceIn(-1.0, 1.0))  // -π/2..π/2, positive = up
                xArr[v * out + u] = (srcWidth  * (0.5 + lon / (2 * Math.PI))).toFloat()
                yArr[v * out + u] = (srcHeight * (0.5 - lat / Math.PI)).toFloat()
            }
        }
        remapX = Mat(out, out, CvType.CV_32FC1).apply { put(0, 0, xArr) }
        remapY = Mat(out, out, CvType.CV_32FC1).apply { put(0, 0, yArr) }
        Log.i(TAG, "SLAM remap tables: ${out}x${out}, fisheye f=${"%.1f".format(fFisheye)} (${SLAM_FISHEYE_FOV_DEG}° FOV), src=${srcWidth}x${srcHeight}")
    }

    private fun copyMediaFrame(frame: MediaFrame, pending: PendingStitchedCapture): StitchedFrameSnapshot? {
        val width = frame.width.takeIf { it > 0 } ?: return null
        val height = frame.height.takeIf { it > 0 } ?: return null
        val planes = frame.planes ?: return null
        val lines = frame.lineSizes ?: IntArray(0)
        val firstPlane = planes.firstOrNull() ?: return null
        val lineSize = lines.firstOrNull()?.takeIf { it > 0 } ?: (width * 4)
        val isYuv420 = planes.size >= 3 &&
            lineSize >= width &&
            firstPlane.capacity() >= lineSize.toLong() * height &&
            (lines.getOrNull(1) ?: 0) >= width / 2 &&
            (lines.getOrNull(2) ?: 0) >= width / 2
        val isRgba = lineSize >= width * 4 &&
            firstPlane.capacity() >= lineSize.toLong() * height
        if (!isYuv420 && !isRgba) {
            Log.w(
                TAG,
                "stitched media frame has unsupported layout: ${width}x$height " +
                    "pixelFormat=${frame.pixelFormat} lineSize=$lineSize capacity=${firstPlane.capacity()}"
            )
            return null
        }

        val pixels = IntArray(width * height)
        val src = firstPlane.duplicate()
        if (isYuv420) {
            val rowBuf = ByteArray(width)
            for (row in 0 until height) {
                src.position(row * lineSize)
                src.get(rowBuf, 0, width)
                val base = row * width
                for (col in 0 until width) {
                    val y = rowBuf[col].toInt() and 0xFF
                    pixels[base + col] = Color.rgb(y, y, y)
                }
            }
        } else {
            val rowBuf = ByteArray(width * 4)
            for (row in 0 until height) {
                src.position(row * lineSize)
                src.get(rowBuf, 0, width * 4)
                val base = row * width
                for (col in 0 until width) {
                    val p = col * 4
                    val r = rowBuf[p].toInt() and 0xFF
                    val g = rowBuf[p + 1].toInt() and 0xFF
                    val b = rowBuf[p + 2].toInt() and 0xFF
                    pixels[base + col] = Color.rgb(r, g, b)
                }
            }
        }
        return StitchedFrameSnapshot(
            file = pending.file,
            timestampSeconds = pending.timestampSeconds,
            width = width,
            height = height,
            pixels = pixels,
        )
    }

    private fun saveMediaFrameSnapshot(snapshot: StitchedFrameSnapshot): Map<String, Any?> {
        val bitmap = Bitmap.createBitmap(snapshot.width, snapshot.height, Bitmap.Config.ARGB_8888)
        bitmap.setPixels(snapshot.pixels, 0, snapshot.width, 0, 0, snapshot.width, snapshot.height)
        return try {
            snapshot.file.parentFile?.mkdirs()
            FileOutputStream(snapshot.file).use { out ->
                bitmap.compress(Bitmap.CompressFormat.JPEG, 86, out)
            }
            mapOf(
                "path" to snapshot.file.absolutePath,
                "timestamp" to snapshot.timestampSeconds,
                "width" to snapshot.width,
                "height" to snapshot.height,
                "projection" to "equirectangular",
            )
        } finally {
            bitmap.recycle()
        }
    }

    companion object {
        private const val TAG = "LiveCameraPreview"
        private const val DEFAULT_PREVIEW_WIDTH = 2656
        private const val DEFAULT_PREVIEW_HEIGHT = 1328
        private const val DEFAULT_PREVIEW_FPS = 30
        private const val BLACK_PREVIEW_TIMEOUT_MS = 5_000L
        private const val STITCHED_FRAME_WIDTH = 2048
        private const val STITCHED_FRAME_HEIGHT = 1024
        private const val STITCHED_FRAME_BITRATE = 10_000_000
        private const val SLAM_FRAME_FPS = 5
        private const val SLAM_INPUT_SIZE = 640
        // 160deg (the original synthetic-fisheye attempt, and what this constant was first
        // set to) completely broke tracking (0/146 frames) on-device: widening FOV at a fixed
        // 640x640 output lowers the synthetic focal length (f = 320/halfFovRad) and therefore
        // feature density EVERYWHERE in the frame, not just at the edges -- at 160deg f drops
        // to 229.2, vs. 320 for the old 90deg pinhole. 110deg keeps f=333.4, slightly denser
        // than the old pinhole, while still buying 20deg of extra margin per side over it.
        private const val SLAM_FISHEYE_FOV_DEG = 110.0
        private const val SLAM_SKIP_FRAMES = 6
        const val EXTRA_STOP_RECORDING_ON_CLOSE = "stop_recording_on_close"

        private var activeActivity: WeakReference<LiveCameraPreviewActivity>? = null

        fun closeActivePreview() {
            activeActivity?.get()?.finish()
        }

        fun captureActivePreviewFrame(
            file: File,
            timestampSeconds: Double,
            onSaved: (Map<String, Any?>?) -> Unit,
        ) {
            val activity = activeActivity?.get()
            if (activity == null || activity.isFinishing || activity.isDestroyed) {
                onSaved(null)
                return
            }
            activity.capturePreviewFrame(file, timestampSeconds, onSaved)
        }
    }

    private data class PendingStitchedCapture(
        val file: File,
        val timestampSeconds: Double,
        val onSaved: (Map<String, Any?>?) -> Unit,
    )

    private data class StitchedFrameSnapshot(
        val file: File,
        val timestampSeconds: Double,
        val width: Int,
        val height: Int,
        val pixels: IntArray,
    )
}
