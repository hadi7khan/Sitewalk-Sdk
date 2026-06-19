package com.example.sitewalk

import android.content.Context
import android.os.Handler
import android.os.Looper
import android.util.Log
import org.opencv.core.Mat
import java.io.File
import java.util.concurrent.CountDownLatch
import java.util.concurrent.atomic.AtomicBoolean
import java.util.concurrent.atomic.AtomicInteger

/**
 * Bridges [TrajectoryController] (Flutter method-channel side) and
 * [LiveCameraPreviewActivity] (camera-frame side) for `source: "insta360_live"`.
 *
 * Runs [LiveSlamProcessor] on a dedicated thread with an 8MB stack — ORB-SLAM3's
 * feature-extraction recursion overflows the default 1MB Android thread stack.
 */
object LiveSlamSession {
    private const val TAG = "LiveSlamSession"
    private const val STACK_SIZE_BYTES = 8L * 1024 * 1024
    private const val AWAIT_TIMEOUT_SECONDS = 120L

    @Volatile private var processor: LiveSlamProcessor? = null
    @Volatile private var handler: Handler? = null
    @Volatile private var notifyFlutter: ((String, Any?) -> Unit)? = null
    private val active = AtomicBoolean(false)
    private val frameInFlight = AtomicBoolean(false)
    private val queuedSlamFrames = AtomicInteger(0)

    fun isActive(): Boolean = active.get()

    /** Starts the SLAM session synchronously; returns false if the engine could not start. */
    fun start(context: Context, captureId: String, notifyFlutter: (String, Any?) -> Unit): Boolean {
        if (active.get()) {
            return true
        }
        this.notifyFlutter = notifyFlutter

        val readyLatch = CountDownLatch(1)
        var threadHandler: Handler? = null
        Thread(null, {
            Looper.prepare()
            threadHandler = Handler(Looper.myLooper()!!)
            readyLatch.countDown()
            Looper.loop()
        }, "sitewalk-live-slam", STACK_SIZE_BYTES).start()
        readyLatch.await(AWAIT_TIMEOUT_SECONDS, java.util.concurrent.TimeUnit.SECONDS)

        val activeHandler = threadHandler ?: return false
        val imageDirectory = File(
            context.getExternalFilesDir(null),
            "Sitewalk/Captures/${safeId(captureId)}/Images",
        )
        val engine = Orbslam3Engine()
        if (!engine.isAvailable()) {
            notifyFlutter(
                "onTrajectoryError",
                "ORB-SLAM3 Android backend is unavailable: ${engine.backendStatus()}"
            )
            activeHandler.looper.quitSafely()
            return false
        }

        val paths = try {
            SlamAssets.ensureReady(context) { status ->
                notifyFlutter("onVocabLoadStatus", status)
            }
        } catch (error: Throwable) {
            Log.e(TAG, "Failed to prepare SLAM assets", error)
            activeHandler.looper.quitSafely()
            return false
        }

        if (!engine.start(paths.vocabularyPath, paths.settingsPath)) {
            notifyFlutter("onVocabLoadStatus", "error:${engine.backendStatus()}")
            activeHandler.looper.quitSafely()
            return false
        }

        val proc = LiveSlamProcessor(
            context = context,
            engine = engine,
            notifyFlutter = notifyFlutter,
            captureStitchedFrame = { timestampSeconds, file, onSaved ->
                LiveCameraPreviewActivity.captureActivePreviewFrame(file, timestampSeconds, onSaved)
            },
        )

        val resultLatch = CountDownLatch(1)
        var started = false
        activeHandler.post {
            started = try {
                proc.start(captureId, imageDirectory)
            } catch (error: Throwable) {
                Log.e(TAG, "Failed to start live SLAM session", error)
                false
            }
            resultLatch.countDown()
        }
        resultLatch.await(AWAIT_TIMEOUT_SECONDS, java.util.concurrent.TimeUnit.SECONDS)

        if (!started) {
            engine.destroy()
            activeHandler.looper.quitSafely()
            return false
        }

        handler = activeHandler
        processor = proc
        queuedSlamFrames.set(0)
        active.set(true)
        return true
    }

    fun notifyStatus(status: String) {
        notifyFlutter?.invoke("onTrajectoryPoint", mapOf("status" to status))
    }

    /**
     * Feeds one equirectangular RGBA frame from the camera preview pipeline.
     * Non-blocking: drops the frame if the previous one is still being tracked.
     * [rgba] is cloned before this returns, so the caller retains ownership.
     */
    fun feedFrame(rgba: Mat) {
        // Retained for compatibility with older call sites. The live pipeline now
        // feeds preprocessed grayscale SLAM frames via feedSlamFrame().
    }

    /**
     * Feeds one preprocessed 640x640 grayscale SLAM frame. Unlike [feedFrame],
     * this queues a small Mat instead of cloning the full camera preview frame,
     * so Android can keep up with the iOS-style 10 fps SLAM feed much better.
     */
    fun feedSlamFrame(gray: Mat, sourceWidth: Int, sourceHeight: Int, isDualFisheye: Boolean) {
        if (!active.get()) return
        val activeHandler = handler ?: return
        if (queuedSlamFrames.incrementAndGet() > MAX_QUEUED_SLAM_FRAMES) {
            queuedSlamFrames.decrementAndGet()
            return
        }

        val copy = gray.clone()
        activeHandler.post {
            try {
                processor?.onSlamFrame(copy, sourceWidth, sourceHeight, isDualFisheye)
            } catch (error: Throwable) {
                Log.e(TAG, "Live SLAM frame processing failed", error)
            } finally {
                copy.release()
                queuedSlamFrames.decrementAndGet()
            }
        }
    }

    /** Stops the session synchronously and returns the trajectory payload, or null if not active. */
    fun stop(): Map<String, Any?>? {
        if (!active.getAndSet(false)) {
            return null
        }
        val activeHandler = handler
        val proc = processor
        handler = null
        processor = null
        notifyFlutter = null
        queuedSlamFrames.set(0)
        if (activeHandler == null || proc == null) {
            return null
        }

        // Discard any SLAM frames still queued in the handler so proc.stop() runs
        // immediately rather than waiting for all pending frames to drain (which can
        // take 5+ seconds at 5 fps with a full 20-frame queue).
        activeHandler.removeCallbacksAndMessages(null)

        val resultLatch = CountDownLatch(1)
        var payload: Map<String, Any?>? = null
        activeHandler.post {
            payload = try {
                proc.stop()
            } catch (error: Throwable) {
                Log.e(TAG, "Failed to stop live SLAM session", error)
                null
            }
            resultLatch.countDown()
        }
        resultLatch.await(AWAIT_TIMEOUT_SECONDS, java.util.concurrent.TimeUnit.SECONDS)
        activeHandler.looper.quitSafely()
        return payload
    }

    private fun safeId(captureId: String): String =
        captureId.replace(Regex("[^A-Za-z0-9._-]"), "_")

    private const val MAX_QUEUED_SLAM_FRAMES = 20
}
