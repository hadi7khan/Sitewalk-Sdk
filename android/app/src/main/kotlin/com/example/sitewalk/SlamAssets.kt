package com.example.sitewalk

import android.content.Context
import java.io.File
import java.io.FileOutputStream

/**
 * Copies the ORB-SLAM3 vocabulary + camera calibration from APK assets to
 * [Context.filesDir] (ORB-SLAM3 reads them via fopen, not AssetManager).
 */
object SlamAssets {
    private const val ASSET_DIR = "orbslam3"
    private const val VOCAB_FILE = "ORBvoc.txt"
    private const val SETTINGS_FILE = "insta360_x5_equirect_kb8.yaml"

    data class Paths(val vocabularyPath: String, val settingsPath: String)

    @Volatile private var cached: Paths? = null

    /** Copies assets if needed, reporting "loading" / "ready" / "error:<msg>" via [onStatus]. */
    fun ensureReady(context: Context, onStatus: (String) -> Unit): Paths {
        cached?.let { return it }
        onStatus("loading")
        return try {
            val paths = Paths(
                // Vocabulary is large (~75 MB); use a marker file so it is only copied once.
                vocabularyPath = copyAsset(context, VOCAB_FILE, useMarker = true).absolutePath,
                // Settings YAML is tiny; always overwrite so camera-model changes take effect
                // without needing a reinstall or manual cache clear.
                settingsPath = copyAsset(context, SETTINGS_FILE, useMarker = false).absolutePath,
            )
            cached = paths
            onStatus("ready")
            paths
        } catch (error: Throwable) {
            onStatus("error:${error.message ?: "Unable to prepare SLAM assets"}")
            throw error
        }
    }

    private fun copyAsset(context: Context, name: String, useMarker: Boolean): File {
        val outDir = File(context.filesDir, ASSET_DIR)
        val outFile = File(outDir, name)
        if (useMarker) {
            val markerFile = File(outDir, ".copied_$name")
            if (outFile.exists() && markerFile.exists()) {
                return outFile
            }
        }
        outDir.mkdirs()
        context.assets.open("$ASSET_DIR/$name").use { input ->
            FileOutputStream(outFile).use { output ->
                input.copyTo(output, bufferSize = 1 shl 20)
            }
        }
        if (useMarker) {
            File(outDir, ".copied_$name").writeText("1")
        }
        return outFile
    }
}
