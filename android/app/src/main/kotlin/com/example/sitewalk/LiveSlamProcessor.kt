package com.example.sitewalk

import android.content.Context
import android.os.SystemClock
import android.util.Log
import org.opencv.core.Mat
import java.io.File
import java.util.concurrent.atomic.AtomicBoolean
import kotlin.math.max
import kotlin.math.min
import kotlin.math.sqrt

/**
 * Live ORB-SLAM3 monocular tracking for the Insta360 encoded preview stream,
 * ported from iOS's Orbslam3LiveProcessor.mm.
 *
 * Frame source: Android's Insta360 SDK exposes a decoded stitched equirectangular
 * preview frame. LiveCameraPreviewActivity remaps that frame to a 640x640
 * perspective input before feeding ORB-SLAM3.
 *
 * Image capture: the same decoded camera frame is saved as a JPEG when the
 * SLAM-distance/time trigger fires.
 */
class LiveSlamProcessor(
    private val context: Context,
    private val engine: Orbslam3Engine,
    private val notifyFlutter: (String, Any?) -> Unit,
    private val captureStitchedFrame: (timestampSeconds: Double, file: File, onSaved: (Map<String, Any?>?) -> Unit) -> Unit,
) {
    companion object {
        private const val TAG = "LiveSlamProcessor"

        private const val SAMPLE_HZ = 10.0
        // Android live SLAM currently uses a conservative pinhole remap from the stitched
        // equirectangular preview, so these thresholds use the pinhole-scale values.
        private const val IMAGE_TRIGGER_DISTANCE = 0.45
        private const val IMAGE_MIN_INTERVAL_S = 4.0
        private const val IMAGE_FALLBACK_INTERVAL_S = 8.0

        private const val SCALE_JUMP_WARMUP_POSE_COUNT = 10
        private const val SCALE_JUMP_MEDIAN_WINDOW = 30
        private const val SCALE_JUMP_RATIO_THRESHOLD = 6.0

        private const val INIT_QUALITY_MIN_POSE_COUNT = 20
        private const val INIT_QUALITY_MAX_POSE_COUNT = 80
        private const val INIT_QUALITY_MIN_DISTANCE = 0.35
        private const val INIT_QUALITY_MIN_CHORD = 0.20
        private const val INIT_QUALITY_MAX_RESET_COUNT = 3
        private const val MIN_SEGMENT_POSE_COUNT = 20
    }

    private val isRunning = AtomicBoolean(false)
    private val pendingImageCapture = AtomicBoolean(false)

    private var captureId: String = ""
    private var startedAt: Double = 0.0
    private var nextSampleTimestamp: Double = 0.0
    private var hasFirstTimestamp = false
    private var firstTimestamp: Double = 0.0

    private val trajectory = mutableListOf<MutableMap<String, Any?>>()
    private val imageSamples = mutableListOf<Map<String, Any?>>()
    private var imageIndex = 0
    private var imageDirectory: File? = null

    private var hasLastPoint = false
    private var lastTx = 0.0
    private var lastTy = 0.0
    private var lastTz = 0.0
    private var distanceSinceLastImage = 0.0
    private var lastImageCaptureAt = 0.0

    private var consecutiveTrackingFailures = 0
    private var currentMapSegmentId = 0
    private var bridgeEventCount = 0
    private var lastMapId = 0L
    private var hasLastMapId = false

    private var initQualityResetCount = 0
    private var initQualityAccepted = false
    private var trajectoryQuality = "initializing"

    private var totalFramesFed = 0
    private var totalFramesTracked = 0
    private var lastStatusAt = 0.0
    private var didLogFrameDimensions = false
    private var lastFedStatusAt = 0.0

    /** Resets the (already-loaded) ORB-SLAM3 session and per-walk state. */
    fun start(captureId: String, imageDirectory: File?): Boolean {
        engine.reset()

        this.captureId = captureId
        this.imageDirectory = imageDirectory
        imageDirectory?.mkdirs()

        startedAt = nowSeconds()
        nextSampleTimestamp = 0.0
        hasFirstTimestamp = false
        firstTimestamp = 0.0
        hasLastPoint = false
        lastTx = 0.0; lastTy = 0.0; lastTz = 0.0
        distanceSinceLastImage = 0.0
        lastImageCaptureAt = 0.0
        imageIndex = 0
        consecutiveTrackingFailures = 0
        currentMapSegmentId = 0
        bridgeEventCount = 0
        lastMapId = 0L
        hasLastMapId = false
        initQualityResetCount = 0
        initQualityAccepted = false
        trajectoryQuality = "initializing"
        totalFramesFed = 0
        totalFramesTracked = 0
        lastStatusAt = 0.0
        didLogFrameDimensions = false
        pendingImageCapture.set(false)
        trajectory.clear()
        imageSamples.clear()

        isRunning.set(true)
        notifyFlutter(
            "onTrajectoryStarted",
            mapOf(
                "captureId" to captureId,
                "source" to "insta360_live",
                "startedAt" to startedAt,
                "status" to "Initializing live SLAM...",
            ),
        )
        return true
    }

    fun onSlamFrame(gray: Mat, sourceWidth: Int, sourceHeight: Int, isDualFisheye: Boolean) {
        if (!isRunning.get()) return

        val now = nowSeconds()
        if (!hasFirstTimestamp) {
            firstTimestamp = now
            hasFirstTimestamp = true
        }
        val slamTimestamp = max(0.0, now - firstTimestamp)

        totalFramesFed++
        if (!didLogFrameDimensions) {
            didLogFrameDimensions = true
            val frameMode = if (isDualFisheye) "dual-fisheye" else "decoded-preview"
            Log.i(TAG, "$frameMode frame: ${sourceWidth}x$sourceHeight -> slam input ${gray.cols()}x${gray.rows()}")
            notifyFlutter(
                "onTrajectoryPoint",
                mapOf("status" to "SLAM $frameMode frames ${sourceWidth}x$sourceHeight -> ${gray.cols()}x${gray.rows()}"),
            )
        }

        val pose = engine.trackFrame(
            gray = matToByteArray(gray),
            width = gray.cols(),
            height = gray.rows(),
            stride = gray.cols(),
            timestampSeconds = slamTimestamp,
        )

        if (pose != null) {
            handleTracked(pose, slamTimestamp)
        } else {
            handleNotTracked(slamTimestamp)
        }

        val statusNow = SystemClock.elapsedRealtime() / 1000.0
        if (statusNow - lastFedStatusAt >= 5.0) {
            lastFedStatusAt = statusNow
            Log.i(TAG, "live SLAM frames: fed=$totalFramesFed tracked=$totalFramesTracked elapsed=${"%.1f".format(slamTimestamp)}s")
            if (totalFramesTracked == 0) {
                notifyFlutter(
                    "onTrajectoryPoint",
                    mapOf("status" to "Initializing live SLAM... $totalFramesFed frames, 0 tracked"),
                )
            }
        }

        maybeCapturePano(slamTimestamp)
    }

    /** Stops tracking and returns the trajectory/image payload, shaped like TrajectoryController.lastPayload(). */
    fun stop(): Map<String, Any?> {
        isRunning.set(false)

        val fed = totalFramesFed
        val tracked = totalFramesTracked
        val trackPct = if (fed > 0) 100.0 * tracked / fed else 0.0
        Log.i(TAG, "walk summary: $tracked/$fed frames tracked (${"%.0f".format(trackPct)}%%), " +
            "$bridgeEventCount bridge event(s), ${trajectory.size} trajectory poses")

        val allTrajectory = trajectory.toList()
        var selectedSegmentId = 0
        var mapSegmentCount = 0
        val rawTrajectory = bestTrajectorySegment(allTrajectory) { id, count ->
            selectedSegmentId = id
            mapSegmentCount = count
        }
        var repairedScaleJumpCount = 0
        val repairedTrajectory = removeScaleJumps(rawTrajectory) { repairedScaleJumpCount = it }
        if (repairedScaleJumpCount > 0) {
            Log.i(TAG, "removeScaleJumps: repaired $repairedScaleJumpCount step(s) -- " +
                "a real quick turn can look like a scale jump and get flattened here")
        }

        val allImageSamples = synchronized(imageSamples) { imageSamples.toList() }
        val filteredImageSamples = imageSamplesForTrajectorySegment(allImageSamples, repairedTrajectory)
        val imagePaths = filteredImageSamples.mapNotNull { it["path"] as? String }

        // Skip the first ~3s of poses -- ORB-SLAM3 monocular runs its first local bundle
        // adjustment shortly after initialization, which can cause a scale correction that
        // creates a visible kink at the start of the path. Gated by elapsed time, not a fixed
        // pose count: this ran at a fixed "30 poses" (ported from iOS's 10fps feed, where 30
        // poses ~ 3s) while Android only feeds ~5fps, so 30 poses was ~6s here -- silently
        // discarding up to half of a short walk's poses, including real turns, from the
        // rendered path.
        val coordsSkipSeconds = 3.0
        val coordsFirstTs = repairedTrajectory.firstOrNull()?.get("timestamp") as? Double ?: 0.0
        val coordsLastTs = repairedTrajectory.lastOrNull()?.get("timestamp") as? Double ?: 0.0
        val coordsSource = if (repairedTrajectory.isNotEmpty() &&
            (coordsLastTs - coordsFirstTs) > coordsSkipSeconds * 2.0
        ) {
            repairedTrajectory.filter {
                ((it["timestamp"] as? Double ?: 0.0) - coordsFirstTs) >= coordsSkipSeconds
            }
        } else {
            repairedTrajectory
        }
        val coordinates = normalizedCoordinates(smoothTrajectory(coordsSource))

        val endedAt = nowSeconds()
        val totalDistance = trajectoryDistance(repairedTrajectory)
        val rawDistance = trajectoryDistance(rawTrajectory)
        val allRawDistance = trajectoryDistance(allTrajectory)

        if (mapSegmentCount > 1) {
            trajectoryQuality = "segmented"
        }

        val metadata = mutableMapOf<String, Any?>(
            "engine" to "ORB-SLAM3 Android live monocular",
            "poseCount" to repairedTrajectory.size,
            "trajectoryDistance" to totalDistance,
            "rawTrajectoryDistance" to rawDistance,
            "allRawTrajectoryDistance" to allRawDistance,
            "scaleJumpRepairCount" to repairedScaleJumpCount,
            "trajectoryQuality" to trajectoryQuality,
            "mapSegmentCount" to mapSegmentCount,
            "selectedMapSegment" to selectedSegmentId,
            "allPoseCount" to allTrajectory.size,
            "framesFed" to fed,
            "framesTracked" to tracked,
            "trackingRate" to trackPct,
            "initQualityResetCount" to initQualityResetCount,
            "initQualityAccepted" to initQualityAccepted,
            "imageCount" to filteredImageSamples.size,
            "imageExtractionMode" to "live_insta360_preview_capture",
            "imageProjection" to "stitched_preview",
            "imageSamplingMode" to "distance",
            "imageDistance" to IMAGE_TRIGGER_DISTANCE,
            "imageMinIntervalSeconds" to IMAGE_MIN_INTERVAL_S,
        )
        if (filteredImageSamples.isNotEmpty()) {
            metadata["imageSamples"] = filteredImageSamples
            metadata["imagePaths"] = imagePaths
            imagePaths.firstOrNull()?.let { metadata["imageDirectory"] = File(it).parent }
        }

        engine.destroy()

        return mapOf(
            "captureId" to captureId,
            "source" to "insta360_live",
            "startedAt" to startedAt,
            "endedAt" to endedAt,
            "trajectory" to repairedTrajectory,
            "coordinates" to coordinates,
            "imagePaths" to imagePaths,
            "imageSamples" to filteredImageSamples,
            "exportPath" to "",
            "metadata" to metadata,
        )
    }

    // ── Tracking ───────────────────────────────────────────────────────────

    private fun handleTracked(pose: Orbslam3Pose, slamTimestamp: Double) {
        totalFramesTracked++

        // Log pose coords periodically so we can verify which SLAM axis aligns with walking direction.
        if (totalFramesTracked <= 5 || totalFramesTracked % 10 == 0) {
            Log.i(TAG, "pose $totalFramesTracked: tx=%.3f ty=%.3f tz=%.3f t=%.1fs".format(pose.tx, pose.ty, pose.tz, slamTimestamp))
        }

        // ORB-SLAM3 creates a new (coordinate-incompatible) map after sustained tracking
        // loss. Detect this from the engine's actual Atlas map id — ground truth — rather
        // than guessing from pose position. A position-based guess (e.g. "pose landed near
        // world origin") cannot tell a real map reset apart from a legitimate relocalization
        // back near a previous position, such as a walk that loops back toward its start.
        if (hasLastPoint && hasLastMapId && pose.mapId != lastMapId) {
            bridgeEventCount++
            currentMapSegmentId++
            distanceSinceLastImage = 0.0
            hasLastPoint = false
            trajectoryQuality = "segmented"
            Log.i(TAG, "SLAM map id changed ($lastMapId -> ${pose.mapId}) after $consecutiveTrackingFailures " +
                "failures — starting segment $currentMapSegmentId")
        }
        lastMapId = pose.mapId
        hasLastMapId = true

        consecutiveTrackingFailures = 0

        val point = mutableMapOf<String, Any?>(
            "tx" to pose.tx, "ty" to pose.ty, "tz" to pose.tz,
            "qx" to pose.qx, "qy" to pose.qy, "qz" to pose.qz, "qw" to pose.qw,
            "timestamp" to slamTimestamp,
            "segment" to currentMapSegmentId,
        )
        trajectory += point

        if (hasLastPoint) {
            val dx = pose.tx - lastTx
            val dy = pose.ty - lastTy
            val dz = pose.tz - lastTz
            val dist = sqrt(dx * dx + dy * dy + dz * dz)
            if (dist.isFinite()) distanceSinceLastImage += dist
        }
        lastTx = pose.tx; lastTy = pose.ty; lastTz = pose.tz
        hasLastPoint = true

        if (!validateLiveInitialization(slamTimestamp)) {
            return
        }

        val now = SystemClock.elapsedRealtime() / 1000.0
        val distanceTrigger = initQualityAccepted &&
            distanceSinceLastImage >= IMAGE_TRIGGER_DISTANCE &&
            (lastImageCaptureAt == 0.0 || (now - lastImageCaptureAt) >= IMAGE_MIN_INTERVAL_S)
        val timeTrigger = initQualityAccepted &&
            lastImageCaptureAt > 0.0 &&
            (now - lastImageCaptureAt) >= IMAGE_FALLBACK_INTERVAL_S
        val firstImageTrigger = initQualityAccepted &&
            lastImageCaptureAt == 0.0 &&
            trajectory.size >= 10
        if (distanceTrigger || timeTrigger || firstImageTrigger) {
            distanceSinceLastImage = 0.0
            lastImageCaptureAt = now
            pendingImageCapture.set(true)
        }

        notifyFlutter("onTrajectoryPoint", point)
    }

    private fun handleNotTracked(@Suppress("UNUSED_PARAMETER") slamTimestamp: Double) {
        consecutiveTrackingFailures++

        val now = SystemClock.elapsedRealtime() / 1000.0
        if (now - lastStatusAt >= 1.5) {
            lastStatusAt = now
            notifyFlutter(
                "onTrajectoryPoint",
                mapOf("status" to if (trajectory.isEmpty()) "Initializing live SLAM..." else "Tracking path..."),
            )
        }
        if (initQualityAccepted && lastImageCaptureAt > 0.0 && (now - lastImageCaptureAt) >= IMAGE_FALLBACK_INTERVAL_S) {
            lastImageCaptureAt = now
            pendingImageCapture.set(true)
        }
    }

    private fun validateLiveInitialization(timestamp: Double): Boolean {
        if (initQualityAccepted || trajectory.size < INIT_QUALITY_MIN_POSE_COUNT) {
            return true
        }

        val distance = trajectoryDistance(trajectory)
        val chord = trajectoryChord(trajectory)
        val hasUsableBaseline = distance >= INIT_QUALITY_MIN_DISTANCE || chord >= INIT_QUALITY_MIN_CHORD
        if (hasUsableBaseline) {
            initQualityAccepted = true
            trajectoryQuality = "good"
            notifyFlutter("onTrajectoryPoint", mapOf("status" to "Tracking path..."))
            return true
        }

        val shouldReset = trajectory.size >= INIT_QUALITY_MAX_POSE_COUNT || timestamp >= 8.0
        if (shouldReset && initQualityResetCount < INIT_QUALITY_MAX_RESET_COUNT) {
            resetCompressedLiveMap()
            return false
        }

        if (shouldReset) {
            initQualityAccepted = true
            trajectoryQuality = "low_confidence"
            notifyFlutter("onTrajectoryPoint", mapOf("status" to "Tracking path... low confidence"))
        }
        return true
    }

    private fun resetCompressedLiveMap() {
        initQualityResetCount++
        Log.i(TAG, "rejected compressed init map $initQualityResetCount/$INIT_QUALITY_MAX_RESET_COUNT " +
            "(poses=${trajectory.size})")

        engine.reset()
        trajectory.clear()
        synchronized(imageSamples) {
            imageSamples.clear()
        }
        imageIndex = 0
        hasLastPoint = false
        lastTx = 0.0; lastTy = 0.0; lastTz = 0.0
        distanceSinceLastImage = 0.0
        lastImageCaptureAt = 0.0
        consecutiveTrackingFailures = 0
        currentMapSegmentId = 0
        lastMapId = 0L
        hasLastMapId = false
        trajectoryQuality = "reinitializing"
        pendingImageCapture.set(false)

        notifyFlutter("onTrajectoryPoint", mapOf("status" to "Keep walking... stabilizing SLAM scale"))
    }

    // ── Image capture ─────────────────────────────────────────────────────

    private fun maybeCapturePano(@Suppress("UNUSED_PARAMETER") rgba: Mat, timestampSeconds: Double) {
        maybeCapturePano(timestampSeconds)
    }

    private fun maybeCapturePano(timestampSeconds: Double) {
        // Unconditional wall-clock fallback: first image ~5s after start even
        // if SLAM never initializes, then periodically. Distance-triggered
        // images still come from handleTracked once initialization is accepted.
        if (isRunning.get()) {
            val now = SystemClock.elapsedRealtime() / 1000.0
            if (lastImageCaptureAt == 0.0 && (now - startedAt) >= 5.0) {
                lastImageCaptureAt = now
                pendingImageCapture.set(true)
            } else if (lastImageCaptureAt > 0.0 && (now - lastImageCaptureAt) >= IMAGE_FALLBACK_INTERVAL_S) {
                lastImageCaptureAt = now
                pendingImageCapture.set(true)
            }
        }

        if (!pendingImageCapture.compareAndSet(true, false)) {
            return
        }
        val dir = imageDirectory ?: return
        val index = imageIndex++
        val ms = (timestampSeconds * 1000.0).toLong()
        val filename = "pano_%04d_%06dms.jpg".format(index, ms)
        val file = File(dir, filename)

        captureStitchedFrame(timestampSeconds, file) { sample ->
            if (sample == null) {
                Log.w(TAG, "stitched preview capture failed for $filename")
                return@captureStitchedFrame
            }
            synchronized(imageSamples) {
                imageSamples += sample
            }
            Log.i(TAG, "saved stitched preview image $index at ${"%.2f".format(timestampSeconds)}s -> $filename")
        }
    }

    // ── Frame conversion ─────────────────────────────────────────────────

    private fun matToByteArray(mat: Mat): ByteArray {
        val bytes = ByteArray(mat.rows() * mat.cols() * mat.channels())
        mat.get(0, 0, bytes)
        return bytes
    }

    private fun nowSeconds(): Double = SystemClock.elapsedRealtime() / 1000.0

    private fun frameTimestamp(now: Double): Double =
        if (hasFirstTimestamp) max(0.0, now - firstTimestamp) else 0.0
}

// ── Trajectory post-processing (ported from Orbslam3LiveProcessor.mm) ────────

private fun trajectoryDistance(trajectory: List<Map<String, Any?>>): Double {
    if (trajectory.size < 2) return 0.0
    var total = 0.0
    for (i in 1 until trajectory.size) {
        val a = trajectory[i - 1]
        val b = trajectory[i]
        val dx = (b["tx"] as Double) - (a["tx"] as Double)
        val dy = (b["ty"] as Double) - (a["ty"] as Double)
        val dz = (b["tz"] as Double) - (a["tz"] as Double)
        val step = sqrt(dx * dx + dy * dy + dz * dz)
        if (step.isFinite()) total += step
    }
    return total
}

private fun trajectoryChord(trajectory: List<Map<String, Any?>>): Double {
    if (trajectory.size < 2) return 0.0
    val a = trajectory.first()
    val b = trajectory.last()
    val dx = (b["tx"] as Double) - (a["tx"] as Double)
    val dy = (b["ty"] as Double) - (a["ty"] as Double)
    val dz = (b["tz"] as Double) - (a["tz"] as Double)
    val chord = sqrt(dx * dx + dy * dy + dz * dz)
    return if (chord.isFinite()) chord else 0.0
}

private fun sortedMedian(values: List<Double>): Double {
    if (values.isEmpty()) return 0.0
    val sorted = values.sorted()
    val mid = sorted.size / 2
    return if (sorted.size % 2 == 1) sorted[mid] else 0.5 * (sorted[mid - 1] + sorted[mid])
}

private fun removeScaleJumps(
    trajectory: List<MutableMap<String, Any?>>,
    onJumpCount: (Int) -> Unit,
): List<MutableMap<String, Any?>> {
    onJumpCount(0)
    if (trajectory.size < LiveSlamProcessorConstants.SCALE_JUMP_WARMUP_POSE_COUNT + 3) {
        return trajectory
    }

    val repaired = mutableListOf<MutableMap<String, Any?>>()
    repaired += trajectory.first()

    var offX = 0.0; var offY = 0.0; var offZ = 0.0
    val recentSteps = mutableListOf<Double>()
    var jumpCount = 0

    for (i in 1 until trajectory.size) {
        val prevRaw = trajectory[i - 1]
        val currRaw = trajectory[i]
        var dx = (currRaw["tx"] as Double) - (prevRaw["tx"] as Double)
        var dy = (currRaw["ty"] as Double) - (prevRaw["ty"] as Double)
        var dz = (currRaw["tz"] as Double) - (prevRaw["tz"] as Double)
        var step = sqrt(dx * dx + dy * dy + dz * dz)

        val median = sortedMedian(recentSteps)
        val isJump = i >= LiveSlamProcessorConstants.SCALE_JUMP_WARMUP_POSE_COUNT &&
            recentSteps.size >= min(10, LiveSlamProcessorConstants.SCALE_JUMP_MEDIAN_WINDOW) &&
            median > 1e-6 &&
            step.isFinite() &&
            step > median * LiveSlamProcessorConstants.SCALE_JUMP_RATIO_THRESHOLD

        if (isJump) {
            val scale = median / max(step, 1e-9)
            offX += dx * (1.0 - scale)
            offY += dy * (1.0 - scale)
            offZ += dz * (1.0 - scale)
            jumpCount++
            step = median
        }

        val point = HashMap(currRaw)
        point["tx"] = (currRaw["tx"] as Double) - offX
        point["ty"] = (currRaw["ty"] as Double) - offY
        point["tz"] = (currRaw["tz"] as Double) - offZ
        repaired += point

        if (step.isFinite() && step > 1e-9) {
            recentSteps += step
            if (recentSteps.size > LiveSlamProcessorConstants.SCALE_JUMP_MEDIAN_WINDOW) {
                recentSteps.removeAt(0)
            }
        }
    }

    onJumpCount(jumpCount)
    return repaired
}

private fun bestTrajectorySegment(
    trajectory: List<MutableMap<String, Any?>>,
    onSegmentInfo: (selectedSegmentId: Int, segmentCount: Int) -> Unit,
): List<MutableMap<String, Any?>> {
    onSegmentInfo(0, 0)
    if (trajectory.isEmpty()) return emptyList()

    val segments = LinkedHashMap<Int, MutableList<MutableMap<String, Any?>>>()
    for (point in trajectory) {
        val key = (point["segment"] as? Int) ?: 0
        segments.getOrPut(key) { mutableListOf() } += point
    }
    onSegmentInfo(0, segments.size)
    if (segments.size <= 1) return trajectory

    var bestKey = 0
    var best = emptyList<MutableMap<String, Any?>>()
    var bestDistance = -1.0
    for ((key, candidate) in segments) {
        if (candidate.size < LiveSlamProcessorConstants.MIN_SEGMENT_POSE_COUNT) continue
        val distance = trajectoryDistance(candidate)
        if (distance > bestDistance) {
            bestDistance = distance
            bestKey = key
            best = candidate
        }
    }

    if (best.isEmpty()) {
        for ((key, candidate) in segments) {
            if (candidate.size > best.size) {
                bestKey = key
                best = candidate
            }
        }
    }

    onSegmentInfo(bestKey, segments.size)
    return best
}

private fun imageSamplesForTrajectorySegment(
    imageSamples: List<Map<String, Any?>>,
    trajectory: List<Map<String, Any?>>,
): List<Map<String, Any?>> {
    if (imageSamples.isEmpty() || trajectory.isEmpty()) return emptyList()

    var minTs = Double.MAX_VALUE
    var maxTs = -Double.MAX_VALUE
    for (point in trajectory) {
        val ts = point["timestamp"] as? Double ?: continue
        if (ts.isFinite()) {
            minTs = min(minTs, ts)
            maxTs = max(maxTs, ts)
        }
    }
    if (minTs == Double.MAX_VALUE || maxTs == -Double.MAX_VALUE) return imageSamples

    val filtered = imageSamples.filter {
        val ts = it["timestamp"] as? Double ?: return@filter false
        ts.isFinite() && ts >= minTs - 0.5 && ts <= maxTs + 0.5
    }
    return if (filtered.isNotEmpty()) filtered else imageSamples
}

// Half-width is time-based (not a fixed pose count): the original "±3 poses" was ported
// from iOS's ~10fps feed (±3 poses ~ ±0.3s there). Android's actual feed rate varies
// (~4-5fps after tracking loss is excluded), so a fixed pose count silently doubles the
// real-world smoothing duration -- enough to round off a quick turn into a barely-visible
// curve. A time window stays correct regardless of the actual feed rate.
private const val SMOOTH_HALF_WIDTH_SECONDS = 0.3

private fun smoothTrajectory(trajectory: List<MutableMap<String, Any?>>): List<Map<String, Any?>> {
    if (trajectory.size <= 7) return trajectory
    val timestamps = trajectory.map { it["timestamp"] as? Double ?: 0.0 }
    val last = trajectory.size - 1
    return (0..last).map { i ->
        val ts = timestamps[i]
        var lo = i
        while (lo > 0 && ts - timestamps[lo - 1] <= SMOOTH_HALF_WIDTH_SECONDS) lo--
        var hi = i
        while (hi < last && timestamps[hi + 1] - ts <= SMOOTH_HALF_WIDTH_SECONDS) hi++
        var stx = 0.0; var sty = 0.0; var stz = 0.0
        for (j in lo..hi) {
            stx += trajectory[j]["tx"] as Double
            sty += trajectory[j]["ty"] as Double
            stz += trajectory[j]["tz"] as Double
        }
        val count = (hi - lo + 1).toDouble()
        mapOf("tx" to stx / count, "ty" to sty / count, "tz" to stz / count)
    }
}

private fun normalizedCoordinates(trajectory: List<Map<String, Any?>>): List<Map<String, Double>> {
    if (trajectory.isEmpty()) return emptyList()

    val xs = trajectory.map { it["tx"] as Double }
    val ys = trajectory.map { it["tz"] as Double }
    val minX = xs.min(); val maxX = xs.max()
    val minY = ys.min(); val maxY = ys.max()
    val span = maxOf(maxX - minX, maxY - minY, 0.001)

    return trajectory.map {
        mapOf(
            "x" to (((it["tx"] as Double) - minX) / span).coerceIn(0.0, 1.0),
            "y" to (1.0 - (((it["tz"] as Double) - minY) / span)).coerceIn(0.0, 1.0),
        )
    }
}

private object LiveSlamProcessorConstants {
    const val SCALE_JUMP_WARMUP_POSE_COUNT = 10
    const val SCALE_JUMP_MEDIAN_WINDOW = 30
    const val SCALE_JUMP_RATIO_THRESHOLD = 6.0
    const val MIN_SEGMENT_POSE_COUNT = 20
}
