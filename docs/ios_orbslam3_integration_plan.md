# iOS ORB-SLAM3 Offline Integration Plan

## Goal

Port the desktop proof that worked on the WhatsApp/Insta360 video into the iOS
app, so Sitewalk can produce the same JSON trajectory shape from the recorded
Insta360 video:

```json
{
  "source": "orbslam3_ios",
  "trajectory": [],
  "coordinates": [],
  "exportPath": ""
}
```

This should replace the current iOS-only ARKit fallback for the Insta360 path.
ARKit can remain as a fallback, but the target path is:

```text
record Insta360 video
download/copy video locally on iPhone
extract/dewarp frames
run ORB-SLAM3 headless
export Sitewalk trajectory JSON
preview path in Flutter
```

## Current State

- Flutter uses `MethodChannel('com.example.sitewalk/camera')`.
- iOS implementation lives in `ios/Runner/AppDelegate.swift`.
- iOS currently supports live `arkit` trajectory capture through
  `TrajectoryController`.
- Android has an ORB-SLAM3 scaffold/stub, but the working proof is currently
  desktop-only in `tools/orbslam3_offline/`.
- The iOS app path has been added up to the native engine boundary:
  - `processLocalOrbslam3Video({ videoPath, captureId })` is the right first
    test method.
  - `ios/Runner/Orbslam3OfflineProcessor.mm` validates the local video path and
    fails explicitly when the backend is not linked.
  - `ios/Orbslam3/` contains a strict native scaffold for the future static
    library.
- The missing part is not Flutter/iOS routing. The missing part is the actual
  headless ORB-SLAM3 iOS backend: ORB-SLAM3, OpenCV, DBoW2, g2o, Sophus, Eigen,
  and the Objective-C++ frame-to-pose adapter.
- Desktop proof artifacts:
  - `tools/orbslam3_offline/run_orbslam3_offline.py`
  - `tools/orbslam3_offline/setup_orbslam3_desktop.sh`
  - `tools/orbslam3_offline/insta360_perspective_monocular.yaml`
  - `tools/orbslam3_offline/output/whatsapp-trajectory.json`

## Feasibility Answer

Yes, this is possible.

The caveat is that it is a native port/build task, not a small app-code task.
The desktop proof cannot be copied into iOS as-is because iOS cannot run the
desktop ORB-SLAM3 executable. The app needs a compiled iOS library that exposes
ORB-SLAM3 tracking to Objective-C++.

The practical target is:

```text
AVAssetReader frame decode
  -> Objective-C++ adapter
  -> cv::Mat frame
  -> ORB_SLAM3::System.TrackMonocular(...)
  -> pose collection
  -> Sitewalk trajectory JSON
```

What makes it hard:

- ORB-SLAM3 is a desktop-oriented C++ project by default.
- Pangolin/viewer code must be removed or compiled out.
- OpenCV must be available as an iOS framework/xcframework or static build.
- ORB-SLAM3's bundled dependencies must be compiled for `iphoneos` and
  `iphonesimulator`.
- The app must stay headless and avoid desktop-only APIs.
- The first result may still need camera calibration/dewarp tuning before it
  matches the desktop proof well.

What makes it doable:

- ORB-SLAM3 can run headless with `useViewer = false`.
- The monocular path is enough for the first version.
- `AVAssetReader` can feed decoded video frames locally.
- The repo already has the Flutter/native method boundary where the real engine
  should be inserted.

## Important Constraint

ORB-SLAM3 is GPLv3. Linking it into the iOS app has product/licensing
implications. For an internal prototype this may be acceptable. For App Store or
commercial distribution, confirm licensing before shipping.

## Phase 1: Make the Recorded Video Local on iOS

The ORB-SLAM3 runner cannot process a camera URI directly. It needs a local file.

Tasks:

1. Extend `Insta360CameraController.stopRecording` to preserve `videoInfo?.uri`.
2. Add a native method:

   ```text
   downloadLastVideo
   ```

3. Implement it using the Insta360 iOS SDK camera file download API.
4. Save the file under app documents, for example:

   ```text
   Documents/Sitewalk/Videos/<captureId>.mp4
   ```

5. Return the local path to Flutter and store it in the trajectory metadata.

Acceptance check:

```json
{
  "metadata": {
    "videoPath": ".../Documents/Sitewalk/Videos/<captureId>.mp4"
  }
}
```

If the SDK cannot directly download the full video yet, add a temporary
developer method that accepts a bundled/test file path, so the ORB-SLAM3 iOS
pipeline can be tested independently of camera download.

## Phase 2: Decide the iOS Frame Input

The desktop proof worked because ORB-SLAM3 received an image sequence. On iOS we
need the same conceptual input.

Recommended first implementation:

```text
AVAssetReader -> CVPixelBuffer frames -> grayscale/perspective frame -> ORB-SLAM3
```

For the first port, use the same assumptions as the successful desktop proof:

- fixed sample rate: `10 fps`
- image size from the video
- headless ORB-SLAM3
- same output conversion as the Python runner

Later, improve accuracy by using Insta360 SDK dewarp/stabilized perspective
rendering before frames enter ORB-SLAM3.

## Phase 3: Build ORB-SLAM3 for iOS

Create a native library target that is separate from `Runner`. This is the
actual missing backend.

Suggested files:

```text
ios/Orbslam3/
  CMakeLists.txt
  build_orbslam3_ios.sh
  include/
  src/
  ThirdParty/
    OpenCV/
    ORB_SLAM3/
  Vocabulary/ORBvoc.txt
  Config/insta360_perspective_monocular.yaml
```

Build outputs:

```text
ios/Orbslam3/build/iphoneos/libsitewalk_orbslam3_ios.a
ios/Orbslam3/build/iphonesimulator/libsitewalk_orbslam3_ios.a
```

Use a headless build:

- Do not link Pangolin into the app.
- Patch/use `ORB_SLAM3::System(..., false)` for no viewer.
- Compile only the pieces needed for monocular tracking.
- Keep DBoW2, g2o, Sophus, Eigen, and OpenCV available for iOS.

OpenCV options:

- Preferred: use an iOS OpenCV framework/xcframework.
- Alternative: build OpenCV iOS from source with only needed modules.

Recommended build order:

1. Vendor or reference a patched ORB-SLAM3 checkout at:

   ```text
   ios/Orbslam3/ThirdParty/ORB_SLAM3
   ```

   or pass it into CMake as:

   ```text
   -DORBSLAM3_ROOT_DIR=/absolute/path/to/ORB_SLAM3
   ```

2. Add OpenCV for iOS at:

   ```text
   ios/Orbslam3/ThirdParty/OpenCV/OpenCV.xcframework
   ```

   Minimum practical modules for the first port:

   ```text
   core imgproc features2d calib3d video
   ```

3. Patch ORB-SLAM3 for a headless iOS build:

   - remove Pangolin from required dependencies
   - exclude viewer/drawer source files
   - compile with C++17 and `libc++`
   - avoid desktop file dialogs/windows/log paths
   - keep `System`, `Tracking`, `Frame`, `Map`, `Atlas`, `KeyFrame`,
     `Optimizer`, and trajectory save/access code

4. Build ORB-SLAM3 dependencies for iOS:

   ```text
   DBoW2
   g2o
   Sophus
   Eigen headers
   ```

5. Build the wrapper library:

   ```text
   ios/Orbslam3/build/iphoneos/libsitewalk_orbslam3_ios.a
   ios/Orbslam3/build/iphonesimulator/libsitewalk_orbslam3_ios.a
   ```

6. Link the Runner target against:

   ```text
   libsitewalk_orbslam3_ios.a
   OpenCV.xcframework
   libc++.tbd
   Accelerate.framework
   ```

   and define:

   ```text
   SITEWALK_ORBSLAM3_AVAILABLE=1
   ```

Acceptance check:

The iOS static library links in a tiny command-style test target or unit target
without referencing AppKit/Pangolin.

### Phase 3A: What "Port ORB-SLAM3 to iOS" Actually Means

This is possible, but it is different from the macOS proof.

The macOS proof used a desktop ORB-SLAM3 executable from a local ORB-SLAM3
checkout. The script extracted frames with `ffmpeg`, launched ORB-SLAM3's
desktop `mono_tum` binary, then converted `CameraTrajectory.txt` or
`KeyFrameTrajectory.txt` into Sitewalk JSON.

iOS cannot run that desktop executable. The iPhone app needs ORB-SLAM3 compiled
into an iOS-compatible static library and called through Objective-C++.

Required iOS artifacts:

```text
ios/Orbslam3/build/iphoneos/libsitewalk_orbslam3_ios.a
ios/Orbslam3/build/iphonesimulator/libsitewalk_orbslam3_ios.a
ios/Orbslam3/ThirdParty/OpenCV/OpenCV.xcframework
ios/Orbslam3/Vocabulary/ORBvoc.txt
ios/Orbslam3/Config/insta360_perspective_monocular.yaml
```

Recommended dependency approach:

1. Use a patched ORB-SLAM3 checkout as the source root.
2. Use OpenCV's iOS framework/xcframework or build OpenCV from source for iOS.
3. Build ORB-SLAM3 dependencies for iOS:
   - DBoW2
   - g2o
   - Sophus
   - Eigen headers
4. Build only headless monocular tracking pieces into
   `libsitewalk_orbslam3_ios.a`.

ORB-SLAM3 source patches likely needed:

1. Disable Pangolin and all viewer/drawer code for iOS.
2. Avoid desktop-only headers and APIs.
3. Make `System` usable with `useViewer = false`.
4. Ensure all C++ code compiles with iOS `libc++` and arm64.
5. Keep trajectory export available without writing to process-global desktop
   paths.

Suggested build script:

```text
ios/Orbslam3/build_orbslam3_ios.sh
```

The script should:

1. Accept `ORBSLAM3_ROOT_DIR=/path/to/ORB_SLAM3`.
2. Accept `OPENCV_IOS_DIR=/path/to/OpenCV.xcframework`.
3. Configure CMake for `iphoneos` arm64.
4. Configure CMake for `iphonesimulator` arm64.
5. Build static libraries.
6. Optionally combine device/simulator outputs into an xcframework:

   ```text
   ios/Orbslam3/build/sitewalk_orbslam3_ios.xcframework
   ```

Suggested script shape:

```bash
#!/usr/bin/env bash
set -euo pipefail

: "${ORBSLAM3_ROOT_DIR:?Set ORBSLAM3_ROOT_DIR=/path/to/ORB_SLAM3}"
: "${OPENCV_IOS_DIR:?Set OPENCV_IOS_DIR=/path/to/OpenCV.xcframework}"

cmake -S ios/Orbslam3 -B ios/Orbslam3/build/iphoneos \
  -G Xcode \
  -DCMAKE_SYSTEM_NAME=iOS \
  -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DORBSLAM3_ROOT_DIR="$ORBSLAM3_ROOT_DIR" \
  -DOPENCV_IOS_DIR="$OPENCV_IOS_DIR"

cmake --build ios/Orbslam3/build/iphoneos --config Release

cmake -S ios/Orbslam3 -B ios/Orbslam3/build/iphonesimulator \
  -G Xcode \
  -DCMAKE_SYSTEM_NAME=iOS \
  -DCMAKE_OSX_SYSROOT=iphonesimulator \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DORBSLAM3_ROOT_DIR="$ORBSLAM3_ROOT_DIR" \
  -DOPENCV_IOS_DIR="$OPENCV_IOS_DIR"

cmake --build ios/Orbslam3/build/iphonesimulator --config Release
```

The exact CMake link lines will depend on whether ORB-SLAM3 dependencies are
built as separate static libraries or folded into one wrapper archive.

Acceptance checks:

1. `libsitewalk_orbslam3_ios.a` exists for `iphoneos`.
2. `libsitewalk_orbslam3_ios.a` exists for `iphonesimulator`.
3. A tiny Objective-C++ file can include ORB-SLAM3 headers and instantiate:

   ```cpp
   ORB_SLAM3::System slam(vocabulary, settings, ORB_SLAM3::System::MONOCULAR, false);
   ```

4. The app links with `SITEWALK_ORBSLAM3_AVAILABLE=1`.
5. `Orbslam3OfflineProcessor.mm` no longer returns
   `ORBSLAM3_FAILED` for "backend is not linked".

### Phase 3B: Minimal Native API To Expose

Do not expose ORB-SLAM3 C++ classes directly to Swift. Keep the Swift/Flutter
surface stable and hide C++ behind Objective-C++.

Recommended C++ wrapper API:

```cpp
namespace sitewalk_orbslam3_ios {

struct PoseSample {
  double timestampSeconds;
  double tx;
  double ty;
  double tz;
  double qx;
  double qy;
  double qz;
  double qw;
};

struct RunOptions {
  const char* vocabularyPath;
  const char* settingsPath;
  double fps;
};

bool backend_available();

std::vector<PoseSample> process_monocular_video(
    const char* videoPath,
    const RunOptions& options,
    std::string* errorMessage);

}  // namespace sitewalk_orbslam3_ios
```

`Orbslam3OfflineProcessor.mm` should own:

- `AVAssetReader` setup
- pixel buffer conversion into OpenCV `cv::Mat`
- timestamps
- converting `PoseSample` into the same Sitewalk JSON shape used by the desktop
  proof

The wrapper library should own:

- ORB-SLAM3 `System` lifetime
- calls to `TrackMonocular`
- shutdown
- pose extraction from tracked frames/keyframes

### Phase 3C: Frame-to-Pose Adapter

After the iOS static library links, implement the real adapter inside:

```text
ios/Runner/Orbslam3OfflineProcessor.mm
```

Adapter flow:

```text
AVAssetReader
  -> CMSampleBuffer
  -> CVPixelBuffer
  -> cv::Mat BGR/gray frame
  -> optional resize/dewarp
  -> ORB_SLAM3::System.TrackMonocular(frame, timestamp)
  -> Shutdown()
  -> trajectory poses
  -> Sitewalk JSON
```

For the first working version, match the desktop proof as closely as possible:

- `10 fps`
- same camera YAML assumptions
- same normalized coordinate logic
- same quaternion/translation fields
- no Pangolin/viewer

Acceptance check:

Running `processLocalOrbslam3Video({ videoPath, captureId })` on the same
WhatsApp/Insta360 video should produce a non-empty trajectory whose normalized
path visually resembles:

```text
tools/orbslam3_offline/output/whatsapp-trajectory.json
```

## Phase 4: Add an Objective-C++ Bridge

Swift should not call ORB-SLAM3 C++ directly. Add an Objective-C++ wrapper.

Suggested files:

```text
ios/Runner/Orbslam3OfflineProcessor.h
ios/Runner/Orbslam3OfflineProcessor.mm
ios/Runner/Orbslam3TrajectoryModels.swift
```

Wrapper API:

```objc
@interface Orbslam3OfflineProcessor : NSObject
- (NSDictionary *)processVideoAtPath:(NSString *)videoPath
                            captureId:(NSString *)captureId
                             settings:(NSString *)settingsPath
                           vocabulary:(NSString *)vocabularyPath
                                  fps:(double)fps
                                error:(NSError **)error;
@end
```

Internally:

1. Create `ORB_SLAM3::System`.
2. Decode frames from `AVAssetReader` or receive `CVPixelBuffer`s from Swift.
3. Convert to `cv::Mat`.
4. Call `TrackMonocular(image, timestamp)`.
5. Shutdown.
6. Export keyframe trajectory in memory or to a temp TUM file.
7. Convert TUM poses to Sitewalk JSON.

## Phase 5: Add iOS Trajectory Source `orbslam3`

Change iOS behavior in `TrajectoryController`.

Current logic:

```swift
source = "arkit"
```

Target logic:

```swift
if requestedSource == "orbslam3" || requestedSource == "insta360_slam" {
  start lightweight capture bookkeeping only
  after stopRecording, process the local recorded video offline
} else {
  run ARKit live tracking
}
```

Important: `stopTrajectorySession` currently stops immediately after recording
stops. For offline video SLAM, it must either:

- receive the local video path as an argument, or
- ask `Insta360CameraController` for `lastLocalVideoPath`.

Recommended method-channel shape:

```dart
await platform.invokeMethod('startTrajectorySession', {
  'captureId': captureId,
  'source': 'orbslam3',
});

await platform.invokeMethod('stopRecording');

final trajectory = await platform.invokeMethod('stopTrajectorySession', {
  'videoPath': localVideoPath,
});
```

If the app does not yet expose `localVideoPath`, implement native coordination:
`stopRecording` stores it, and `stopTrajectorySession` reads it.

## Phase 6: Keep the Output Identical to Desktop

Use the same normalization logic:

```text
x = normalized tx
y = inverse-normalized tz
```

Payload fields:

```json
{
  "captureId": "...",
  "source": "orbslam3_ios",
  "startedAt": 0,
  "endedAt": 0,
  "trajectory": [
    {
      "tx": 0,
      "ty": 0,
      "tz": 0,
      "qx": 0,
      "qy": 0,
      "qz": 0,
      "qw": 1,
      "timestamp": 0
    }
  ],
  "coordinates": [
    {
      "x": 0,
      "y": 0
    }
  ],
  "exportPath": "...",
  "metadata": {
    "engine": "ORB-SLAM3 iOS offline monocular",
    "videoPath": "...",
    "frameFps": 10,
    "poseCount": 0,
    "trajectoryDistance": 0,
    "warning": "Monocular ORB-SLAM3 scale is arbitrary unless calibrated/scaled."
  }
}
```

## Phase 7: Flutter Changes

Update `lib/src/features/home_screen.dart`:

```dart
final source = defaultTargetPlatform == TargetPlatform.iOS
    ? 'orbslam3'
    : 'orbslam3';
```

For a safer rollout:

```dart
final source = defaultTargetPlatform == TargetPlatform.iOS
    ? 'orbslam3'
    : 'orbslam3';
```

and let native iOS fall back to ARKit if `libsitewalk_orbslam3_ios` is not
available.

Add UI status states:

```text
Tracking path...
Processing video...
Trajectory ready
SLAM failed
Falling back to ARKit
```

## Phase 8: Validation

Use the same WhatsApp video that produced the correct backend-comparable result.

Validation steps:

1. Copy the test video into the iOS app sandbox or bundle for a local test.
2. Run `orbslam3_ios` against that file.
3. Export JSON.
4. Compare:
   - pose count
   - normalized coordinate shape
   - start/end direction
   - key turn locations
5. Compare against:
   - `tools/orbslam3_offline/output/whatsapp-trajectory.json`
   - backend trajectory JSON

Acceptance criteria:

- iOS produces non-empty `trajectory`.
- iOS output shape visually matches desktop/backend.
- No ARKit session is required for `orbslam3_ios`.
- The app remains responsive during processing.

## Recommended Implementation Order

1. Add a local-file-only iOS processor test path.
2. Build/link ORB-SLAM3 headless for iOS.
3. Process a bundled/local test video on-device.
4. Convert result to the existing Sitewalk payload.
5. Wire `stopTrajectorySession` to process the last recorded local video.
6. Implement/download actual Insta360 camera video to local app storage.
7. Improve frame input with Insta360 dewarp/stabilized perspective output.

## Known Risks

- Raw 360 equirectangular frames are not ideal ORB-SLAM3 input.
- Monocular ORB-SLAM3 has arbitrary scale.
- WhatsApp compression may reduce feature quality.
- iPhone CPU processing may take several seconds for longer videos.
- ORB-SLAM3 GPLv3 may block production distribution.
- iOS native build is the hard part: C++ ABI, OpenCV iOS, and static linking
  must be handled carefully.

## First Concrete Coding Task

Implement a local test method before touching camera download:

```text
processLocalOrbslam3Video({ videoPath, captureId })
```

This lets us verify the native iOS ORB-SLAM3 port using a known local file. Once
that works, connect it to the real recording flow.
