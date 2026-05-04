package com.example.sitewalk

import android.graphics.Color
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.view.Gravity
import android.view.ViewGroup
import android.widget.Button
import android.widget.FrameLayout
import android.widget.LinearLayout
import android.widget.Toast
import androidx.activity.ComponentActivity
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.params.RenderModel
import com.arashivision.sdkmedia.player.listener.PlayerViewListener
import com.arashivision.sdkmedia.player.video.InstaVideoPlayerView
import com.arashivision.sdkmedia.player.video.VideoParamsBuilder
import com.arashivision.sdkmedia.work.WorkWrapper

class PanoramaVideoPreviewActivity : ComponentActivity() {
    private lateinit var playerView: InstaVideoPlayerView
    private lateinit var workWrapper: WorkWrapper
    private val mainHandler = Handler(Looper.getMainLooper())
    private var isPlaneStitchMode = false

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val videoPath = intent.getStringExtra(EXTRA_VIDEO_PATH)
        if (videoPath.isNullOrBlank()) {
            Toast.makeText(this, "Preview file not found", Toast.LENGTH_SHORT).show()
            finish()
            return
        }

        InstaMediaSDK.init(application)

        val root = FrameLayout(this).apply {
            setBackgroundColor(Color.BLACK)
        }

        playerView = InstaVideoPlayerView(this).apply {
            setLifecycle(lifecycle)
            setPlayerViewListener(object : PlayerViewListener {
                override fun onLoadingFinish() {
                    if (!isPlaneStitchMode) {
                        switchPerspectiveMode()
                    }
                }

                override fun onFail(errorCode: Int, errorMsg: String?) {
                    Toast.makeText(
                        this@PanoramaVideoPreviewActivity,
                        errorMsg ?: "Unable to preview 360 video",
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
        root.addView(buildControls())
        setContentView(root)

        prepareWorkWrapper(videoPath)
    }

    override fun onDestroy() {
        if (::playerView.isInitialized) {
            playerView.destroy()
        }
        super.onDestroy()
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

        val modeButton = Button(this).apply {
            text = "Stitched"
            setOnClickListener {
                if (isPlaneStitchMode) {
                    playPerspectivePreview()
                    text = "Stitched"
                } else {
                    playStitchedPreview()
                    text = "360"
                }
            }
        }

        controls.addView(closeButton)
        controls.addView(modeButton)

        val params = FrameLayout.LayoutParams(
            ViewGroup.LayoutParams.WRAP_CONTENT,
            ViewGroup.LayoutParams.WRAP_CONTENT
        ).apply {
            gravity = Gravity.TOP or Gravity.END
        }
        controls.layoutParams = params

        return controls
    }

    private fun prepareWorkWrapper(videoPath: String) {
        Toast.makeText(this, "Loading 360 metadata...", Toast.LENGTH_SHORT).show()
        Thread {
            try {
                val wrapper = WorkWrapper(videoPath)
                wrapper.loadExtraData()

                mainHandler.post {
                    if (isFinishing || isDestroyed) {
                        return@post
                    }

                    workWrapper = wrapper
                    playPerspectivePreview()
                }
            } catch (error: Exception) {
                mainHandler.post {
                    Toast.makeText(
                        this,
                        error.message ?: "Unable to load 360 metadata",
                        Toast.LENGTH_LONG
                    ).show()
                }
            }
        }.start()
    }

    private fun playPerspectivePreview() {
        if (!::workWrapper.isInitialized) {
            Toast.makeText(this, "360 metadata is still loading", Toast.LENGTH_SHORT).show()
            return
        }

        isPlaneStitchMode = false
        playerView.prepare(
            workWrapper,
            VideoParamsBuilder()
                .setAutoPlayAfterPrepared(true)
                .setGestureEnabled(true)
                .setIsLooping(true)
                .setRenderModel(RenderModel.AUTO)
        )
        playerView.play()
    }

    private fun playStitchedPreview() {
        if (!::workWrapper.isInitialized) {
            Toast.makeText(this, "360 metadata is still loading", Toast.LENGTH_SHORT).show()
            return
        }

        isPlaneStitchMode = true
        playerView.prepare(
            workWrapper,
            VideoParamsBuilder()
                .setAutoPlayAfterPrepared(true)
                .setGestureEnabled(true)
                .setIsLooping(true)
                .setRenderModel(RenderModel.PLANE_STITCH)
                .setScreenRatio(2, 1)
        )
        playerView.play()
    }

    companion object {
        const val EXTRA_VIDEO_PATH = "video_path"
    }
}
