package com.example.sitewalk

import android.content.Context
import java.io.File

/**
 * Offline ORB-SLAM3 analysis entry point for recorded Insta360 video.
 *
 * This class deliberately does not fall back to optical flow/dead reckoning.
 * Until a native ORB-SLAM3 Android build and JNI tracking adapter are present,
 * it fails with an actionable message.
 */
class NativeOrbslam3VideoAnalyzer(
    @Suppress("unused") private val context: Context,
    private val onProgress: ((String) -> Unit)? = null
) {
    fun analyze(videoFile: File): List<Map<String, Double>> {
        check(videoFile.exists() && videoFile.length() > 0L) {
            "Video file missing or empty: ${videoFile.absolutePath}"
        }

        val engine = Orbslam3Engine()
        try {
            check(engine.isAvailable()) { engine.backendStatus() }
            onProgress?.invoke("ORB-SLAM3 native backend found")
            error(
                "ORB-SLAM3 native backend is present, but the frame-to-pose JNI adapter is not implemented yet. " +
                    "Next step: wire ORB_SLAM3::System with vocabulary, camera config, frame timestamps, and pose export."
            )
        } finally {
            engine.destroy()
        }
    }
}
