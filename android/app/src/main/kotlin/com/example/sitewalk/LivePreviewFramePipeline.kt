package com.example.sitewalk

import android.util.Log
import com.arashivision.onestream.ImageData
import com.arashivision.onestream.OneStreamPipeline
import com.arashivision.onestream.pipeline.ICameraLivePipline
import com.arashivision.onestream.pipeline.ICameraPreviewPipeline
import com.arashivision.onestream.pipeline.ICameraPreviewScreenCaptureCallback

/**
 * Forwards all Insta360 preview pipeline events to the player delegate.
 *
 * The raw H.264 preview stream uses a proprietary Insta360 tiling format whose
 * H.264 SPS reports non-standard dimensions (e.g. 5128×529). MediaCodec decodes
 * this literally, producing a garbage tile slab rather than a real video frame —
 * it cannot be used for SLAM. SLAM frames come from startExtractMediaFrame in
 * LiveCameraPreviewActivity, which gives the GPU-stitched equirectangular output.
 */
class LivePreviewFramePipeline(
    private val delegate: ICameraPreviewPipeline?,
    private val probeContext: () -> String = { "" },
) : ICameraPreviewPipeline {
    private var videoCallbackCount = 0

    override fun onAudioStream(timestamp: Long, data: ByteArray?) {
        delegate?.onAudioStream(timestamp, data)
    }

    override fun onVideoStream(images: Array<ImageData>?) {
        logVideoProbe(images)
        delegate?.onVideoStream(images)
    }

    override fun onExposureStream(timestamp: Long, exposureTime: Double) {
        delegate?.onExposureStream(timestamp, exposureTime)
    }

    override fun onGyroStream(data: ByteArray?, timestamp: Long) {
        delegate?.onGyroStream(data, timestamp)
    }

    override fun onP3Algorithm(data: ByteArray?, timestamp: Long) {
        delegate?.onP3Algorithm(data, timestamp)
    }

    override fun onUpdatePreviewDelta(deltaNs: Long) {
        delegate?.onUpdatePreviewDelta(deltaNs)
    }

    override fun onStartLive(recordParam: OneStreamPipeline.RecordParam?, livePipeline: ICameraLivePipline?) {
        delegate?.onStartLive(recordParam, livePipeline)
    }

    override fun onStopLive() {
        delegate?.onStopLive()
    }

    override fun onScreenCapture(
        width: Int,
        height: Int,
        path: String?,
        callback: ICameraPreviewScreenCaptureCallback?,
    ) {
        delegate?.onScreenCapture(width, height, path, callback)
    }

    fun release() {}

    private fun logVideoProbe(images: Array<ImageData>?) {
        val callbackIndex = ++videoCallbackCount
        val streamCount = images?.size ?: 0
        val shouldLog = callbackIndex <= DETAILED_VIDEO_PROBE_COUNT ||
            callbackIndex % PERIODIC_VIDEO_PROBE_INTERVAL == 0
        if (!shouldLog) return

        val context = probeContext().takeIf { it.isNotBlank() } ?: "context=unknown"
        Log.i(PROBE_TAG, "callback=$callbackIndex streams=$streamCount $context")
        images?.forEachIndexed { index, image ->
            val data = image.data
            val csd = image.csd
            Log.i(
                PROBE_TAG,
                "  stream[$index] ${image.width}x${image.height}@${image.fps} " +
                    "tsNs=${image.timestampNs} flags=${image.flags} h265=${image.isH265} " +
                    "offset=${image.data_offset} size=${image.data_size} total=${image.totalSize} " +
                    "csd=${csd?.size ?: 0} dataHead=${hexHead(data, image.data_offset, image.data_size)} " +
                    "csdHead=${hexHead(csd, 0, csd?.size ?: 0)} " +
                    "nal=${describeNal(data, image.data_offset, image.data_size, image.isH265)}"
            )
        }
    }

    private fun hexHead(bytes: ByteArray?, offset: Int, size: Int): String {
        if (bytes == null || size <= 0 || offset < 0 || offset >= bytes.size) return "-"
        val count = minOf(size, bytes.size - offset, HEX_HEAD_BYTES)
        return (0 until count).joinToString(" ") {
            "%02X".format(bytes[offset + it].toInt() and 0xFF)
        }
    }

    private fun describeNal(bytes: ByteArray?, offset: Int, size: Int, h265: Boolean): String {
        if (bytes == null || size <= 0 || offset < 0 || offset >= bytes.size) return "none"
        val end = minOf(bytes.size, offset + size)
        var i = offset
        while (i + 4 < end) {
            val startCodeLength = when {
                bytes[i].toInt() == 0 &&
                    bytes[i + 1].toInt() == 0 &&
                    bytes[i + 2].toInt() == 1 -> 3
                i + 4 < end &&
                    bytes[i].toInt() == 0 &&
                    bytes[i + 1].toInt() == 0 &&
                    bytes[i + 2].toInt() == 0 &&
                    bytes[i + 3].toInt() == 1 -> 4
                else -> 0
            }
            if (startCodeLength > 0 && i + startCodeLength < end) {
                val header = bytes[i + startCodeLength].toInt() and 0xFF
                val nalType = if (h265) {
                    (header ushr 1) and 0x3F
                } else {
                    header and 0x1F
                }
                return if (h265) "h265_type=$nalType" else "h264_type=$nalType"
            }
            i++
        }
        return "no_start_code"
    }

    private companion object {
        private const val PROBE_TAG = "PreviewProbe"
        private const val DETAILED_VIDEO_PROBE_COUNT = 30
        private const val PERIODIC_VIDEO_PROBE_INTERVAL = 120
        private const val HEX_HEAD_BYTES = 32
    }
}
