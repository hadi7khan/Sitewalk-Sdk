package com.example.sitewalk

import android.util.Log

/**
 * Thin availability wrapper for the native ORB-SLAM3 adapter.
 *
 * The real tracking bridge should be added here once ORB-SLAM3 has an Android
 * arm64-v8a build and the app has calibrated camera parameters/vocabulary paths.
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

    fun isAvailable(): Boolean = libraryLoaded && nativeIsAvailable()

    fun backendStatus(): String {
        if (!libraryLoaded) {
            return "ORB-SLAM3 JNI library is not packaged in this APK: ${loadError ?: "unknown load error"}"
        }
        return nativeBackendStatus()
    }

    fun destroy() {
        if (libraryLoaded) {
            nativeDestroy()
        }
    }

    private external fun nativeIsAvailable(): Boolean
    private external fun nativeBackendStatus(): String
    private external fun nativeDestroy()
}
