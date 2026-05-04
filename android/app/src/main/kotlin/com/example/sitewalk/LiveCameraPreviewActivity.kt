package com.example.sitewalk

import android.app.Activity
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
import com.arashivision.sdkcamera.camera.preview.PreviewParamsBuilder
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.params.RenderModel
import com.arashivision.sdkmedia.player.capture.CaptureParamsBuilderV2
import com.arashivision.sdkmedia.player.capture.InstaCapturePlayerView
import com.arashivision.sdkmedia.player.config.InstaStabType
import com.arashivision.sdkmedia.player.listener.PlayerViewListener
import java.lang.ref.WeakReference

class LiveCameraPreviewActivity : ComponentActivity(), IPreviewStatusListener {
    private lateinit var playerView: InstaCapturePlayerView
    private lateinit var statusText: TextView
    private lateinit var progressBar: ProgressBar
    private val cameraManager = InstaCameraManager.getInstance()
    private val mainHandler = Handler(Looper.getMainLooper())
    private var previewOpened = false
    private var stopRecordingOnClose = false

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
                    cameraManager.setPipeline(playerView.pipeline)
                    showLoading(false, null)
                }

                override fun onFirstFrameRender() {
                    showLoading(false, null)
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
        closePreviewStream()
        if (stopRecordingOnClose) {
            stopRecording()
        }
        super.onDestroy()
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
            val builder = PreviewParamsBuilder()
                .setPreviewType(InstaCameraManager.PREVIEW_TYPE_RECORD)
                .setAudioEnabled(false)
            cameraManager.startPreviewStream(builder)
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

    private fun closePreviewStream() {
        try {
            cameraManager.setPreviewStatusChangedListener(null)
            if (previewOpened || cameraManager.previewStatus != InstaCameraManager.PREVIEW_STATUS_IDLE) {
                cameraManager.closePreviewStream()
            }
            playerView.setKeepScreenOn(false)
            playerView.destroy()
        } catch (error: Exception) {
            Log.e(TAG, "Failed to close preview stream", error)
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

    companion object {
        private const val TAG = "LiveCameraPreview"
        private const val DEFAULT_PREVIEW_WIDTH = 2656
        private const val DEFAULT_PREVIEW_HEIGHT = 1328
        private const val DEFAULT_PREVIEW_FPS = 30
        const val EXTRA_STOP_RECORDING_ON_CLOSE = "stop_recording_on_close"

        private var activeActivity: WeakReference<Activity>? = null

        fun closeActivePreview() {
            activeActivity?.get()?.finish()
        }
    }
}
