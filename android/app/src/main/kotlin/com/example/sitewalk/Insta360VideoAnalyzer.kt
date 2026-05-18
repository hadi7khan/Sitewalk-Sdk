package com.example.sitewalk

import android.app.Application
import android.content.Context
import android.graphics.Bitmap
import android.media.MediaMetadataRetriever
import android.util.Log
import com.arashivision.sdkmedia.InstaMediaSDK
import com.arashivision.sdkmedia.work.WorkWrapper
import org.opencv.android.OpenCVLoader
import org.opencv.android.Utils
import org.opencv.core.Mat
import org.opencv.core.MatOfByte
import org.opencv.core.MatOfFloat
import org.opencv.core.MatOfPoint
import org.opencv.core.MatOfPoint2f
import org.opencv.core.TermCriteria
import org.opencv.imgproc.Imgproc
import org.opencv.video.Video
import java.io.File
import kotlin.math.abs
import kotlin.math.cos
import kotlin.math.sin
import kotlin.math.sqrt

/**
 * Gyro-heading + optical-flow-speed visual odometry for recorded Insta360 video.
 *
 * Three things that were wrong before this version
 * ──────────────────────────────────────────────────
 * 1. OPTION_CLOSEST_SYNC returned the same key frame for multiple consecutive
 *    5-fps requests, making optical flow zero and producing an alternating
 *    "jump / freeze / jump / freeze" position pattern.
 *    Fix: OPTION_CLOSEST decodes the actual frame at each timestamp.
 *
 * 2. yawAxisByPeakToMean / dominantVarianceAxis chose the wrong gyro axis when
 *    the walk had few turns — an axis with a small DC bias would be picked
 *    instead of the true yaw axis, giving only ~2°/s linear heading drift
 *    instead of detecting actual 90° turns.
 *    Fix: dominantTurnAxisAndSign accumulates unit rotation vectors during
 *    ALL large-magnitude samples (turns + any strong rotation). The dominant
 *    direction is the world-up axis; its sign tells us which way is CCW.
 *
 * 3. gyroT0ms was anchored to the first gyro sample, but the Insta360 camera
 *    starts recording gyro before the video starts. This caused the gyro loop
 *    to integrate pre-walk motion into the first frames, and could delay
 *    detection of the actual turn by the pre-roll duration.
 *    Fix: align the gyro timeline to wrapper.getFirstFrameTimeOffset().
 */
class Insta360VideoAnalyzer(
    private val context: Context,
    private val onProgress: ((String) -> Unit)? = null
) {
    companion object {
        private const val TAG = "Insta360VideoAnalyzer"

        private const val TARGET_FPS = 5

        const val FRAME_W = 480
        const val FRAME_H = 240

        private const val MAX_FEATURES = 200

        // Median optical flow below this → camera is stationary
        private const val STILL_THRESHOLD_PX = 1.5

        // Nominal flow at 1.2 m/s, 5 fps, features ~1 m away (typical indoor),
        // full 360° equirectangular at 480 px wide:
        // flow = (1.2/5/1) * (480/2π) ≈ 18 px
        private const val NOMINAL_FLOW_PX = 18.0
        private const val WALK_SPEED_M_S = 1.2

        // Gyro: samples above this are treated as deliberate rotation (turns)
        private const val TURN_THRESHOLD_RAD_S = 0.3
        private const val GYRO_DEADBAND_RAD_S = 0.05
        private const val GYRO_LOOKAHEAD_MS = 5.0
    }

    init {
        check(OpenCVLoader.initLocal()) { "OpenCV failed to initialize" }
    }

    fun analyze(videoFile: File): List<Map<String, Double>> {
        check(videoFile.exists() && videoFile.length() > 0L) {
            "Video file missing or empty: ${videoFile.absolutePath}"
        }

        InstaMediaSDK.init(context.applicationContext as Application)
        val wrapper = WorkWrapper(videoFile.absolutePath)
        wrapper.loadExtraData()

        val gyroRaw = wrapper.getGyroInfo() ?: emptyArray()
        check(gyroRaw.isNotEmpty()) { "No gyro data in video — cannot estimate heading." }

        val durationMs = wrapper.getDurationInMs()
        check(durationMs > 0) { "Could not read video duration" }

        val sortedGyro = gyroRaw.sortedBy { it.timestamp }

        // The Insta360 starts recording gyro BEFORE the video begins. Anchor the
        // gyro timeline to the actual first video frame so the integration starts
        // at the right moment. Falls back to first gyro sample if unavailable.
        val videoStartMs: Double = try {
            val offset = wrapper.getFirstFrameTimeOffset().toDouble()
            if (offset > sortedGyro.first().timestamp) {
                Log.d(TAG, "getFirstFrameTimeOffset()=$offset — using as video start")
                offset
            } else {
                Log.d(TAG, "getFirstFrameTimeOffset() <= first gyro sample — using first gyro sample")
                sortedGyro.first().timestamp.toDouble()
            }
        } catch (e: Exception) {
            Log.w(TAG, "getFirstFrameTimeOffset() unavailable: ${e.message}")
            sortedGyro.first().timestamp.toDouble()
        }

        val (yawAxis, yawSign) = dominantTurnAxisAndSign(sortedGyro)

        Log.i(TAG, "Video: ${durationMs / 1000}s, ${sortedGyro.size} gyro samples, yaw axis=$yawAxis sign=$yawSign videoStartMs=$videoStartMs")
        onProgress?.invoke("Loaded ${sortedGyro.size} IMU samples — ${durationMs / 1000}s video")

        val durationUs      = durationMs * 1000L
        val frameIntervalUs = 1_000_000L / TARGET_FPS
        val frameIntervalS  = 1.0 / TARGET_FPS

        val retriever = MediaMetadataRetriever()
        retriever.setDataSource(videoFile.absolutePath)

        val poses     = mutableListOf<Map<String, Double>>()
        var prevGray: Mat? = null
        var prevPts:  MatOfPoint2f? = null

        var tx      = 0.0
        var tz      = 0.0
        var heading = 0.0

        var gyroIdx       = 0
        var lastGyroOffMs = 0.0

        var frameCount = 0
        var timeUs     = 0L
        val t0         = System.currentTimeMillis() / 1000.0

        poses += makePose(tx, tz, heading, t0)

        while (timeUs <= durationUs) {
            val frameMs = timeUs / 1000.0

            // ── integrate gyro up to this frame ──────────────────────────────
            while (gyroIdx < sortedGyro.size) {
                val g         = sortedGyro[gyroIdx]
                val gyroOffMs = g.timestamp.toDouble() - videoStartMs

                if (gyroOffMs < 0.0) { gyroIdx++; continue }   // pre-video sample
                if (gyroOffMs > frameMs + GYRO_LOOKAHEAD_MS) break

                val dt        = ((gyroOffMs - lastGyroOffMs) / 1000.0).coerceIn(0.0, 0.25)
                lastGyroOffMs = gyroOffMs

                val rawRate = when (yawAxis) {
                    0    -> g.rotation_x
                    1    -> g.rotation_y
                    else -> g.rotation_z
                }
                val yawRate = if (abs(rawRate) < GYRO_DEADBAND_RAD_S) 0.0 else rawRate * yawSign
                heading += yawRate * dt
                gyroIdx++
            }

            // ── decode actual frame (not nearest key frame) ───────────────────
            // OPTION_CLOSEST_SYNC returns the same key frame for multiple
            // consecutive 5-fps requests, making optical flow zero for those
            // pairs. OPTION_CLOSEST decodes the actual frame at timeUs.
            val bmp = retriever.getFrameAtTime(timeUs, MediaMetadataRetriever.OPTION_CLOSEST)
            if (bmp != null) {
                val currGray = bitmapToGrayMat(bmp)
                bmp.recycle()

                val prev = prevGray
                val pts  = prevPts
                val forwardDist = if (prev != null && pts != null && pts.rows() >= 10) {
                    flowForwardDistance(prev, currGray, pts, frameIntervalS)
                } else {
                    0.0
                }

                tx += cos(heading) * forwardDist
                tz += sin(heading) * forwardDist

                if (prevGray != null) {
                    poses += makePose(tx, tz, heading, t0 + timeUs / 1_000_000.0)
                }

                prevPts?.release()
                prevPts = detectFeatures(currGray)
                prevGray?.release()
                prevGray = currGray
                frameCount++

                if (frameCount % 10 == 0) {
                    val pct = (timeUs * 100L / durationUs).toInt()
                    onProgress?.invoke("Analyzing: $pct% ($frameCount frames)")
                }
            }

            timeUs += frameIntervalUs
        }

        prevPts?.release()
        prevGray?.release()
        retriever.release()

        Log.i(TAG, "Done: $frameCount frames → ${poses.size} poses")
        check(poses.size > 1) { "Analysis produced no poses." }
        return poses
    }

    // ── gyro axis detection ───────────────────────────────────────────────────

    /**
     * Finds the camera axis that aligns with world-up AND the sign convention
     * for CCW rotation, by accumulating unit rotation vectors from all
     * high-magnitude gyro samples (turns + strong intentional rotations).
     *
     * Why this is better than variance or peak-to-mean
     * ─────────────────────────────────────────────────
     * Variance and peak/mean only find which axis is "most active". They can
     * pick a pitch or roll axis that happens to be busy from walking steps, and
     * they give no sign information. By accumulating UNIT vectors from samples
     * above [TURN_THRESHOLD_RAD_S], turns in the same physical direction (world-
     * up axis, CCW or CW) add up constructively. Walking-step oscillations
     * cancel out because they are bi-directional on the pitch/roll axes.
     *
     * The dominant component of the sum vector is the world-up axis.
     * The sign of that component tells us which direction is CCW.
     *
     * Falls back to (1, +1.0) = camera Y, positive if too few samples found.
     */
    private fun dominantTurnAxisAndSign(
        samples: List<com.arashivision.insta360.basemedia.asset.GyroInfo>
    ): Pair<Int, Double> {
        var sumX = 0.0; var sumY = 0.0; var sumZ = 0.0
        var count = 0

        for (s in samples) {
            val mag = sqrt(
                s.rotation_x * s.rotation_x +
                s.rotation_y * s.rotation_y +
                s.rotation_z * s.rotation_z
            )
            if (mag > TURN_THRESHOLD_RAD_S) {
                sumX += s.rotation_x / mag
                sumY += s.rotation_y / mag
                sumZ += s.rotation_z / mag
                count++
            }
        }

        Log.d(TAG, "Turn axis sums: x=${"%.2f".format(sumX)} y=${"%.2f".format(sumY)} z=${"%.2f".format(sumZ)} (n=$count)")

        if (count < 5) {
            Log.w(TAG, "Too few large-magnitude gyro samples ($count) — defaulting to Y axis, sign +1")
            return Pair(1, 1.0)
        }

        val absX = abs(sumX); val absY = abs(sumY); val absZ = abs(sumZ)
        return when {
            absX >= absY && absX >= absZ -> Pair(0, if (sumX >= 0) 1.0 else -1.0)
            absY >= absZ                 -> Pair(1, if (sumY >= 0) 1.0 else -1.0)
            else                         -> Pair(2, if (sumZ >= 0) 1.0 else -1.0)
        }
    }

    // ── optical flow ─────────────────────────────────────────────────────────

    private fun flowForwardDistance(
        prev: Mat,
        curr: Mat,
        pts: MatOfPoint2f,
        dtSeconds: Double
    ): Double {
        val nextPts = MatOfPoint2f()
        val status  = MatOfByte()
        val err     = MatOfFloat()

        Video.calcOpticalFlowPyrLK(
            prev, curr, pts, nextPts, status, err,
            org.opencv.core.Size(21.0, 21.0),
            3,
            TermCriteria(TermCriteria.EPS + TermCriteria.COUNT, 30, 0.01)
        )

        val statusArr = status.toArray()
        val prevArr   = pts.toArray()
        val nextArr   = nextPts.toArray()
        nextPts.release(); status.release(); err.release()

        val magnitudes = mutableListOf<Double>()
        for (i in statusArr.indices) {
            if (statusArr[i].toInt() == 1) {
                val fx = nextArr[i].x - prevArr[i].x
                val fy = nextArr[i].y - prevArr[i].y
                magnitudes += sqrt(fx * fx + fy * fy)
            }
        }

        if (magnitudes.isEmpty()) return 0.0
        val medianMag = median(magnitudes)
        if (medianMag < STILL_THRESHOLD_PX) return 0.0

        val speed = (medianMag / NOMINAL_FLOW_PX * WALK_SPEED_M_S).coerceIn(0.0, 4.0)
        return speed * dtSeconds
    }

    private fun detectFeatures(gray: Mat): MatOfPoint2f {
        val corners = MatOfPoint()
        Imgproc.goodFeaturesToTrack(gray, corners, MAX_FEATURES, 0.01, 7.0)
        val pts = MatOfPoint2f()
        if (corners.rows() > 0) pts.fromArray(*corners.toArray())
        corners.release()
        return pts
    }

    // ── helpers ───────────────────────────────────────────────────────────────

    private fun bitmapToGrayMat(src: Bitmap): Mat {
        val scaled = Bitmap.createScaledBitmap(src, FRAME_W, FRAME_H, true)
        val rgba   = Mat()
        Utils.bitmapToMat(scaled, rgba)
        if (scaled !== src) scaled.recycle()
        val gray = Mat()
        Imgproc.cvtColor(rgba, gray, Imgproc.COLOR_RGBA2GRAY)
        rgba.release()
        return gray
    }

    private fun makePose(tx: Double, tz: Double, heading: Double, timestamp: Double): Map<String, Double> =
        mapOf(
            "tx" to tx, "ty" to 0.0, "tz" to tz,
            "qx" to 0.0, "qy" to 0.0,
            "qz" to sin(heading / 2.0), "qw" to cos(heading / 2.0),
            "timestamp" to timestamp
        )

    private fun median(values: List<Double>): Double {
        if (values.isEmpty()) return 0.0
        val sorted = values.sorted()
        val mid    = sorted.size / 2
        return if (sorted.size % 2 == 0) (sorted[mid - 1] + sorted[mid]) / 2.0 else sorted[mid]
    }
}
