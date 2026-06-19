package com.example.sitewalk

import android.util.Log

/** Pose result from a tracked ORB-SLAM3 frame, world-from-camera, meters/quaternion. */
data class Orbslam3Pose(
    val timestampSeconds: Double,
    val tx: Double,
    val ty: Double,
    val tz: Double,
    val qx: Double,
    val qy: Double,
    val qz: Double,
    val qw: Double,
    // ORB-SLAM3 Atlas map id this pose belongs to. Changes only when ORB-SLAM3
    // actually creates a new (coordinate-incompatible) map after sustained
    // tracking loss — ground truth for segmenting the trajectory, unlike
    // guessing a reset from pose position (which can't tell a real reset
    // apart from a legitimate loop-closure return to a previous position).
    val mapId: Long,
)

/**
 * JNI wrapper around the native ORB-SLAM3 monocular tracking session
 * (`sitewalk_orbslam3_android`). One instance corresponds to one tracking
 * session (vocabulary + calibration loaded once, reset between walks).
 */
class Orbslam3Engine {
    companion object {
        private const val TAG = "Orbslam3Engine"

        private var libraryLoaded = false
        private var loadError: String? = null

        init {
            try {
                System.loadLibrary("sitewalk_orbslam3")
                libraryLoaded = true
                Log.i(TAG, "libsitewalk_orbslam3.so loaded")
            } catch (error: UnsatisfiedLinkError) {
                loadError = error.message
                Log.w(TAG, "libsitewalk_orbslam3.so not found: ${error.message}")
            }
        }

        fun isLibraryLoaded(): Boolean = libraryLoaded
        fun loadError(): String? = loadError
    }

    private var handle: Long = 0L

    fun isAvailable(): Boolean = libraryLoaded && nativeIsAvailable()

    fun backendStatus(): String {
        if (!libraryLoaded) {
            return "ORB-SLAM3 JNI library is not packaged in this APK: ${loadError ?: "unknown load error"}"
        }
        return nativeBackendStatus()
    }

    /** Loads the vocabulary + camera calibration and opens a tracking session. */
    fun start(vocabularyPath: String, settingsPath: String): Boolean {
        if (!libraryLoaded) {
            return false
        }
        if (handle != 0L) {
            return true
        }
        val created = nativeCreateSession(vocabularyPath, settingsPath)
        if (created == 0L) {
            Log.w(TAG, "Failed to create ORB-SLAM3 session")
            return false
        }
        handle = created
        return true
    }

    /** Tracks one grayscale frame; returns null if tracking is not yet OK for this frame. */
    fun trackFrame(
        gray: ByteArray,
        width: Int,
        height: Int,
        stride: Int,
        timestampSeconds: Double,
    ): Orbslam3Pose? {
        val activeHandle = handle
        if (activeHandle == 0L) {
            return null
        }
        val result = nativeTrackFrame(activeHandle, gray, width, height, stride, timestampSeconds)
            ?: return null
        return Orbslam3Pose(
            timestampSeconds = timestampSeconds,
            tx = result[0],
            ty = result[1],
            tz = result[2],
            qx = result[3],
            qy = result[4],
            qz = result[5],
            qw = result[6],
            mapId = result[7].toLong(),
        )
    }

    /** Clears the map/tracking state so the session can process a new walk. */
    fun reset() {
        if (handle != 0L) {
            nativeReset(handle)
        }
    }

    /** Shuts down and destroys the native session. */
    fun destroy() {
        if (handle != 0L) {
            nativeDestroySession(handle)
            handle = 0L
        }
    }

    private external fun nativeIsAvailable(): Boolean
    private external fun nativeBackendStatus(): String
    private external fun nativeCreateSession(vocabularyPath: String, settingsPath: String): Long
    private external fun nativeTrackFrame(
        handle: Long,
        gray: ByteArray,
        width: Int,
        height: Int,
        stride: Int,
        timestampSeconds: Double,
    ): DoubleArray?
    private external fun nativeReset(handle: Long)
    private external fun nativeDestroySession(handle: Long)
}
