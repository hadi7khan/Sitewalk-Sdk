# ORB-SLAM3 with Fisheye Model — Implementation Plan

## Goal

Replace the optical flow visual odometry (current `xrslam` source) with full
ORB-SLAM3 running on-device in Android. ORB-SLAM3 provides loop-closure,
metric-scale trajectories (with stereo init), and native fisheye camera support —
giving ARKit/ARCore-quality paths from the Insta360 camera alone.

---

## Why ORB-SLAM3 Over the Current Optical Flow Approach

| | Optical Flow (current) | ORB-SLAM3 |
|---|---|---|
| **Loop closure** | None — drift accumulates | Yes — revisited places snap back |
| **Scale** | Heuristic (NOMINAL_FLOW_PX constant) | Metric (with stereo init or known baseline) |
| **Rotation** | Mean lateral flow (noisy) | Tracked feature homography (accurate) |
| **Feature model** | Shi-Tomasi corners | ORB descriptors (rotation/scale invariant) |
| **Camera model** | Approximate pinhole | KannalaBrandt8 fisheye (exact) |
| **Relocalization** | None | DBoW2 place recognition |

---

## Architecture

```
Insta360 .insv file
       │
       ▼
Insta360VideoAnalyzer.kt          ← decode frames + push to engine
       │
       ▼
OrbSlamEngine.kt  (Kotlin JNI wrapper)
       │
       ▼
libsitewalk_orbslam.so            ← C++ NDK shared library
       │
       ▼
ORB-SLAM3 (C++ core)
  ├── Tracking
  ├── Local Mapping
  ├── Loop Closing  (DBoW2 vocabulary)
  └── Atlas
```

Output: same `tx/ty/tz/qx/qy/qz/qw/timestamp` pose format used by ARCore/ARKit sources.

---

## Step 1 — Clone and Patch ORB-SLAM3 for Android

```bash
git clone https://github.com/UZ-SLAMLab/ORB_SLAM3.git
cd ORB_SLAM3
```

ORB-SLAM3 targets Linux desktop by default. For Android NDK the main patches are:

1. **Remove X11/OpenGL/Pangolin display code** — ORB-SLAM3 has a `USE_PANGOLIN`
   cmake flag; disable it. The System.cc viewer thread must be stubbed or removed.

2. **Replace `std::chrono::steady_clock` clocks** — fine on Android, no change needed.

3. **Stub filesystem paths** — vocabulary file must be loaded from Android assets,
   not a hardcoded `/usr/share/` path. Use `AAssetManager` or copy the `.txt` vocab
   to `context.filesDir` before init.

4. **Disable Python bindings** — not needed, saves build time.

### CMakeLists patch sketch

```cmake
# In ORB-SLAM3's CMakeLists.txt, add an Android guard:
if(ANDROID)
  set(BUILD_PANGOLIN OFF CACHE BOOL "" FORCE)
  add_definitions(-DCOMPILEDWITHC11)
  # no X11, no OpenGL viewer
endif()
```

---

## Step 2 — Build Dependencies for Android ARM64

All deps must be cross-compiled targeting `aarch64-linux-android` (API ≥ 28).

### 2a. Eigen3 (header-only)

```bash
cmake -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 \
      -DCMAKE_INSTALL_PREFIX=$OUT/eigen \
      -S eigen -B build_eigen
cmake --install build_eigen
```

### 2b. OpenCV 4.9 for Android

Use the pre-built OpenCV Android SDK (saves hours):
```
https://opencv.org/releases/ → OpenCV-4.9.0-android-sdk.zip
```
Extract and point cmake to `OpenCV-android-sdk/sdk/native/jni`.

Alternatively, the Maven artifact `org.opencv:opencv:4.9.0` that the app already
depends on includes the `.so` — you can use its headers from the OpenCV source tree
and link against the AAR's `.so` at build time.

### 2c. g2o

```bash
cmake -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 \
      -DBUILD_SHARED_LIBS=OFF \
      -DBUILD_WITH_MARCH_NATIVE=OFF \
      -DCMAKE_INSTALL_PREFIX=$OUT/g2o \
      -S g2o -B build_g2o
cmake --build build_g2o -j8
cmake --install build_g2o
```

### 2d. DBoW2

```bash
cmake -DCMAKE_TOOLCHAIN_FILE=... -DANDROID_ABI=arm64-v8a \
      -DOpenCV_DIR=$OPENCV_ANDROID/sdk/native/jni \
      -DCMAKE_INSTALL_PREFIX=$OUT/dbow2 \
      -S DBoW2 -B build_dbow2
cmake --build build_dbow2 -j8 && cmake --install build_dbow2
```

---

## Step 3 — Write the JNI Wrapper Library

Create `android/app/src/main/cpp/orbslam_jni.cpp`:

```cpp
#include <jni.h>
#include <System.h>   // ORB-SLAM3 header

static ORB_SLAM3::System* gSlam = nullptr;

extern "C" {

JNIEXPORT jboolean JNICALL
Java_com_example_sitewalk_OrbSlamEngine_nativeInit(
    JNIEnv* env, jobject, jstring vocabPath, jstring settingsPath, jint sensor)
{
    const char* vocab    = env->GetStringUTFChars(vocabPath, nullptr);
    const char* settings = env->GetStringUTFChars(settingsPath, nullptr);
    try {
        gSlam = new ORB_SLAM3::System(
            vocab, settings,
            static_cast<ORB_SLAM3::System::eSensor>(sensor),
            false   // no viewer
        );
    } catch (...) {
        gSlam = nullptr;
    }
    env->ReleaseStringUTFChars(vocabPath, vocab);
    env->ReleaseStringUTFChars(settingsPath, settings);
    return gSlam != nullptr;
}

JNIEXPORT jdoubleArray JNICALL
Java_com_example_sitewalk_OrbSlamEngine_nativeTrackMonocular(
    JNIEnv* env, jobject, jbyteArray grayPixels, jint w, jint h, jdouble timestamp)
{
    if (!gSlam) return nullptr;

    jbyte* data = env->GetByteArrayElements(grayPixels, nullptr);
    cv::Mat frame(h, w, CV_8UC1, data);
    Sophus::SE3f pose = gSlam->TrackMonocular(frame, timestamp);
    env->ReleaseByteArrayElements(grayPixels, data, JNI_ABORT);

    // Extract translation + quaternion
    Eigen::Vector3f t = pose.translation();
    Eigen::Quaternionf q(pose.rotationMatrix());
    jdoubleArray result = env->NewDoubleArray(7);
    double buf[7] = { t.x(), t.y(), t.z(), q.x(), q.y(), q.z(), q.w() };
    env->SetDoubleArrayRegion(result, 0, 7, buf);
    return result;
}

JNIEXPORT void JNICALL
Java_com_example_sitewalk_OrbSlamEngine_nativeShutdown(JNIEnv*, jobject)
{
    if (gSlam) { gSlam->Shutdown(); delete gSlam; gSlam = nullptr; }
}

} // extern "C"
```

---

## Step 4 — Write OrbSlamEngine.kt

Create `android/app/src/main/kotlin/com/example/sitewalk/OrbSlamEngine.kt`:

```kotlin
package com.example.sitewalk

class OrbSlamEngine {
    companion object {
        const val SENSOR_MONOCULAR = 0
        const val SENSOR_STEREO    = 1

        init {
            try { System.loadLibrary("sitewalk_orbslam") }
            catch (_: UnsatisfiedLinkError) { /* handled by isAvailable() */ }
        }

        fun isAvailable(): Boolean = runCatching {
            System.loadLibrary("sitewalk_orbslam"); true
        }.getOrDefault(false)
    }

    fun init(vocabPath: String, settingsPath: String, sensor: Int = SENSOR_MONOCULAR): Boolean =
        nativeInit(vocabPath, settingsPath, sensor)

    // Returns [tx, ty, tz, qx, qy, qz, qw] or null if tracking lost
    fun trackMonocular(grayPixels: ByteArray, w: Int, h: Int, timestamp: Double): DoubleArray? =
        nativeTrackMonocular(grayPixels, w, h, timestamp)

    fun shutdown() = nativeShutdown()

    private external fun nativeInit(vocab: String, settings: String, sensor: Int): Boolean
    private external fun nativeTrackMonocular(pixels: ByteArray, w: Int, h: Int, t: Double): DoubleArray?
    private external fun nativeShutdown()
}
```

---

## Step 5 — Camera Settings File (KannalaBrandt8)

Create `android/app/src/main/assets/insta360_x5_fisheye.yaml`:

```yaml
%YAML:1.0

# Camera model: KannalaBrandt8 (equidistant fisheye)
# Calibrate using the OpenCV fisheye calibration tool with a checkerboard.
# The values below are ESTIMATES — replace with measured calibration.
Camera.type: "KannalaBrandt8"

Camera.fx: 500.0     # <- replace with your calibration
Camera.fy: 500.0
Camera.cx: 960.0     # half of video width
Camera.cy: 540.0     # half of video height

# KannalaBrandt distortion coefficients k1..k4
Camera.k1:  0.0      # <- replace with calibration
Camera.k2:  0.0
Camera.k3:  0.0
Camera.k4:  0.0

Camera.width:  1920
Camera.height: 960

Camera.fps: 5
Camera.RGB: 0        # grayscale input

# ORB extractor
ORBextractor.nFeatures: 1000
ORBextractor.scaleFactor: 1.2
ORBextractor.nLevels: 8
ORBextractor.iniThFAST: 20
ORBextractor.minThFAST: 7
```

### How to calibrate

1. Print a 9×6 checkerboard (square size ≥ 25 mm).
2. Record a 60-second Insta360 video moving the checkerboard into many positions.
3. Run the OpenCV fisheye calibration sample against extracted frames:
   ```
   opencv/samples/cpp/calibration.cpp  --mode CALIB_USE_FISHEYE
   ```
4. Replace `fx, fy, cx, cy, k1..k4` in the YAML above.

---

## Step 6 — Update Insta360VideoAnalyzer.kt for ORB-SLAM3

The frame decode pipeline is identical to the current optical flow approach.
Replace the optical flow block with:

```kotlin
// In analyze(), per-frame:
val gray = bitmapToGrayscale(bmp, FRAME_W, FRAME_H)  // ByteArray, not Mat
val result = orbSlamEngine.trackMonocular(gray, FRAME_W, FRAME_H, frameT) ?: return@frame
val (tx, ty, tz, qx, qy, qz, qw) = result
poses += mapOf(
    "tx" to tx, "ty" to ty, "tz" to tz,
    "qx" to qx, "qy" to qy, "qz" to qz, "qw" to qw,
    "timestamp" to (t0 + frameT)
)
```

Key changes vs optical flow:
- `ty` is now real vertical position (not hardcoded 0)
- Rotation is 6-DoF (not just yaw)
- Scale is from ORB-SLAM3 map initialization (not NOMINAL_FLOW_PX heuristic)

---

## Step 7 — DBoW2 Vocabulary

ORB-SLAM3 requires a pre-built ORB vocabulary for loop detection:
```
ORB_SLAM3/Vocabulary/ORBvoc.txt  (~60 MB uncompressed, ~8 MB gzip)
```

On Android, copy this file to `context.filesDir` on first launch (from assets or
download from a URL). The init call blocks until the vocab is loaded (~2–3 s on
Pixel 6).

```kotlin
// In OrbSlamEngine or Application init:
val vocabFile = File(context.filesDir, "ORBvoc.txt")
if (!vocabFile.exists()) {
    context.assets.open("ORBvoc.txt").use { input ->
        vocabFile.outputStream().use { output -> input.copyTo(output) }
    }
}
```

---

## Step 8 — CMakeLists.txt for the JNI Library

In `android/app/src/main/cpp/CMakeLists.txt`, add alongside the existing
`xrslam_jni` target:

```cmake
option(ORBSLAM3_ROOT_DIR "" "")

if(ORBSLAM3_ROOT_DIR)
  add_library(sitewalk_orbslam SHARED orbslam_jni.cpp)

  target_include_directories(sitewalk_orbslam PRIVATE
    ${ORBSLAM3_ROOT_DIR}/include
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/Sophus
    ${EIGEN3_INCLUDE_DIR}
    ${OpenCV_INCLUDE_DIRS}
  )

  target_link_libraries(sitewalk_orbslam
    ${ORBSLAM3_ROOT_DIR}/lib/arm64-v8a/libORB_SLAM3.a
    ${OpenCV_LIBS}
    ${G2O_LIBS}
    ${DBOW2_LIBS}
    android log
  )
endif()
```

Build with:
```bash
./gradlew assembleDebug -Porbslam3_root=/path/to/orbslam3-android-build
```

---

## Known Challenges and Mitigations

| Challenge | Mitigation |
|---|---|
| **GPLv3 license** | ORB-SLAM3 is GPL — the app binary must also be open source, or you need a commercial license negotiated with the authors |
| **Monocular scale ambiguity** | Use stereo if the Insta360 SDK exposes both lenses; or use the "known scale" init from a floor-plane assumption (camera height ≈ 1.6 m) |
| **Fisheye calibration** | Without accurate k1–k4, tracking will fail on wide-angle content; use the checkerboard procedure above |
| **Vocabulary load time** | Load async in a splash screen; show progress bar |
| **Build complexity** | ~4 C++ deps; use a Docker Android NDK build image to reproduce reliably |
| **5 fps frame rate** | ORB-SLAM3 can handle 5 fps in mono mode; increase to 10 fps for more robust initialization (tradeoff: 2× processing time) |
| **Equirectangular vs fisheye** | Use the fisheye camera model and crop the equirectangular central band, OR use the raw dual-fisheye `.insv` stream directly via the Insta360 SDK if accessible |

---

## Integration Touchpoints (files to create/modify)

| File | Change |
|---|---|
| `android/app/src/main/cpp/orbslam_jni.cpp` | **Create** — C++ JNI wrapper |
| `android/app/src/main/cpp/CMakeLists.txt` | **Edit** — add `sitewalk_orbslam` target |
| `android/app/src/main/kotlin/.../OrbSlamEngine.kt` | **Create** — Kotlin JNI wrapper |
| `android/app/src/main/kotlin/.../Insta360VideoAnalyzer.kt` | **Edit** — swap optical flow for ORB-SLAM3 tracking |
| `android/app/src/main/kotlin/.../TrajectoryController.kt` | **Edit** — instantiate `OrbSlamEngine`, copy vocab on first run |
| `android/app/src/main/assets/insta360_x5_fisheye.yaml` | **Create** — camera settings |
| `android/app/src/main/assets/ORBvoc.txt` | **Add** — DBoW2 vocabulary (~8 MB gzip) |

No Flutter (`lib/`) changes are required — the trajectory output format is identical
to the current `xrslam` source.
