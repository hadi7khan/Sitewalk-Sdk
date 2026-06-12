# Live SLAM + 360° Image Extraction Plan — Android

## Context

[live_slam_plan.md](./live_slam_plan.md) implemented and validated live ORB-SLAM3 +
live stitched-image capture on iOS: camera preview stream → real-time SLAM
tracking → distance-triggered 360° images → walk ends with results ready
immediately, no video download.

This doc plans the Android equivalent, to be **prototyped and tested in this
app first**, then ported into the production app once validated — same
approach as the existing `insta360_slam` (offline) prototype described in
[android_insta360_slam_plan.md](./android_insta360_slam_plan.md).

The end goal is the same payload shape and the same `"insta360_live"` source
string Flutter already expects (`lib/src/features/home_screen.dart` calls
`startLiveSlamSession` / `stopLiveSlamSession` and listens for
`onTrajectoryPoint` / `onVocabLoadStatus`). Ideally **zero Dart changes** —
only native Android additions.

---

## The gap: Android is starting from a different point than iOS was

This is the most important difference from the iOS effort, and it changes
where Phase 0 has to start.

| | iOS (before live work) | Android (today) |
|---|---|---|
| ORB-SLAM3 tracking core | `Orbslam3OfflineProcessor.mm` (1537 lines) — full working `track_monochrome_frame` pipeline, used for offline analysis | `orbslam3_jni.cpp` (43 lines) — **availability stub only**. `nativeIsAvailable`/`nativeBackendStatus`/`nativeDestroy`. No frame→pose tracking exists. |
| Offline camera-derived trajectory | ORB-SLAM3 on downloaded video | Insta360's own proprietary `AlgoMonoSequenceStabilizerUtil.getSlamPoseInfo()` (see `TrajectoryController.runInsta360SlamAnalysis`), with a gyro-heading proxy fallback if that native method isn't packaged |
| Live camera-derived trajectory | None — this is what live_slam_plan.md added | None |
| Live processor | New `Orbslam3LiveProcessor.mm` (1135 lines), built on top of the already-working offline tracker | Nothing to build on top of yet |

**Implication:** on iOS, "live" was mostly a plumbing problem (get frames from
the live preview session instead of a decoded video file) because the
tracker already worked. On Android, the ORB-SLAM3 frame→pose JNI bridge
**does not exist at all** — `NativeOrbslam3VideoAnalyzer.analyze()` currently
just throws "JNI adapter not implemented yet". That bridge is now the
critical-path Phase 0, independent of live vs. offline.

This also means there's a fork in the road:

- **Option A — ORB-SLAM3 parity with iOS:** Build the real ORB-SLAM3 Android
  JNI bridge (cross-compile ORB-SLAM3 + Pangolin-free deps for arm64-v8a,
  implement `track_monochrome_frame` equivalent in `orbslam3_jni.cpp`). Gives
  identical engine/quality to iOS, but is a substantial standalone effort
  (toolchain, vocabulary loading, camera calibration for the X5 fisheye on
  Android).
- **Option B — Insta360 native SLAM, made live:** Android already ships
  `AlgoMonoSequenceStabilizerUtil` (used offline today). Check whether the
  Insta360 Android SDK 1.8.2 exposes a *streaming/incremental* variant of this
  (vs. the file-based `GetPoseInfoOffline`). If so, this avoids the ORB-SLAM3
  Android port entirely and reuses a path that's already proven to produce
  real poses (`runInsta360SlamAnalysis`).

Phase 0 below starts with resolving this fork before committing engineering
time, since it determines almost everything downstream.

---

## Architecture target (once Phase 0 is resolved)

```
Insta360 live preview session (already running during recording today,
via LiveCameraPreviewActivity / InstaCapturePlayerView)
  │
  ├── existing on-screen preview (InstaCapturePlayerView, PLANE_STITCH)
  │
  ├── NEW: raw fisheye frame source  ──► LiveSlamProcessor (Kotlin + JNI)
  │         • throttle to 10 fps
  │         • crop first lens → 640×640 (match calibration used by
  │           whichever Phase 0 engine is chosen)
  │         • feed frame → tracker → pose
  │         • emit onTrajectoryPoint to Flutter in real-time
  │         • when distance >= SitewalkImageExtractionDistance (0.45)
  │           → trigger image save
  │
  └── NEW: stitched equirectangular frame source (PLANE_STITCH, 4096x2048)
        • keep latest frame buffer
        • on trigger from LiveSlamProcessor → encode JPEG (quality 0.86),
          same naming/quality as offline (`pano_NNNN_XXXXXXMS.jpg`)
```

### Open question: live raw-frame access on Android SDK

iOS has two distinct pluggables (`INSCameraFishEyeOutput`,
`INSCameraFlatPanoOutput`) that attach to the same media session and deliver
`CVPixelBufferRef` per frame via a delegate callback — no GL involved.

The Android SDK's live preview path used today
(`LiveCameraPreviewActivity`) renders through `InstaCapturePlayerView` +
`cameraManager.pipeline` (GL-based, `RenderModel.PLANE_STITCH`). It is **not
yet confirmed** whether the Android SDK 1.8.2 exposes:

1. A raw dual-fisheye frame callback (`ORIGIN` render model + frame listener,
   or a separate stream/pluggable) — needed for SLAM input, and
2. A way to read back the stitched `PLANE_STITCH` output as pixels (e.g. via
   `glReadPixels` on the pipeline's render target, or a dedicated frame-data
   callback) — needed for live 360° image capture.

**Action item for Phase 1:** grep the Insta360 Android SDK 1.8.2 AAR
(`com.arashivision.sdk:sdkcamera` / `sdkmedia`) for classes/interfaces such as
`VideoFrame`, `FrameData`, `PixelFrame`, `RenderModel.ORIGIN`,
`PreviewStreamListener`, or similar, and check the SDK demo
(`sdk_demo_1.8.1_build_06` / `Android-SDK-V1.10.1` already downloaded under
`~/Downloads`) for any sample using per-frame pixel access during live
preview. If no such raw-frame API exists, the fallback is `glReadPixels` from
the existing GL pipeline surface on a render callback — works for both fisheye
(`RenderModel.ORIGIN`) and stitched (`RenderModel.PLANE_STITCH`) if two
pipelines/players can run concurrently, at some extra GPU cost.

---

## Implementation phases

### Phase 0 — Resolve the tracking-engine fork (prerequisite, most critical)

1. Spend a short, time-boxed investigation on **Option B** first (Insta360
   native SLAM streaming API) — it's the cheaper path if it exists:
   - Check `AlgoMonoSequenceStabilizerUtil` for any incremental/streaming
     pose API alongside `GetPoseInfoOffline`.
   - If found: prototype calling it with short rolling buffers of recent
     preview frames during recording (near-real-time, not necessarily true
     per-frame live).
2. If Option B is a dead end, fall back to **Option A** (ORB-SLAM3 Android
   JNI):
   - Cross-compile ORB-SLAM3 (+ DBoW2, g2o, Sophus, Eigen) for arm64-v8a.
   - Implement `track_monochrome_frame`-equivalent in `orbslam3_jni.cpp`:
     create session with vocabulary + fisheye calibration paths, accept a
     grayscale byte buffer + timestamp, return tracking state + pose.
   - Package `ORBvoc.txt` the same way as iOS (assets, ~139 MB) and add the
     same "preload on camera connect" vocabulary state machine
     (`onVocabLoadStatus`: `loading` / `ready` / `error:<msg>`).
   - This phase alone is comparable in size to the entire iOS
     `Orbslam3OfflineProcessor.mm` — budget accordingly.

Either way, the output of Phase 0 is a Kotlin class (e.g. `Orbslam3Engine` or
a new `SitewalkSlamEngine`) exposing:

```kotlin
fun start(settingsPath: String?): Boolean
fun trackFrame(grayBytes: ByteArray, width: Int, height: Int, timestampMs: Long): PoseResult?
fun reset()
fun shutdown()
```

### Phase 1 — Live raw fisheye frame source

- Resolve the open question above (raw frame API vs. `glReadPixels`).
- New class `LiveSlamProcessor` (Kotlin), analogous to
  `Orbslam3LiveProcessor.mm`:
  - Throttle to 10 fps.
  - Crop/resize first lens to the square size the Phase 0 engine expects
    (OpenCV is already a dependency — reuse `Imgproc` for crop/resize/color
    conversion, same as `Insta360VideoAnalyzer`).
  - Call `engine.trackFrame(...)`.
  - On success: compute running `trajectoryDistance`, emit
    `onTrajectoryPoint`, and when distance >= 0.45 set `pendingImageCapture`.

### Phase 2 — Live stitched panorama capture for 360° images

- Second frame source at `PLANE_STITCH`, 4096×2048 (or best available from
  `curFirstStreamResolution`, upsampled if needed — same quality tradeoff
  iOS accepted).
- Keep latest frame buffer under a lock; on `pendingImageCapture` → encode
  JPEG at quality 0.86, filename `pano_NNNN_XXXXXXMS.jpg`, matching the
  offline naming convention so downstream code is unchanged.

### Phase 3 — `TrajectoryController` / `MainActivity` wiring

`MainActivity.kt`'s method channel handler (`onMethodCall` `when` block,
around `android/app/src/main/kotlin/com/example/sitewalk/MainActivity.kt:30`)
currently has no `"startLiveSlamSession"` / `"stopLiveSlamSession"` cases —
add them, dispatching to `TrajectoryController`:

- `startLiveSlamSession`:
  1. Ensure vocab/engine ready (Phase 0 state machine).
  2. Open the live preview session (reuse `LiveCameraPreviewActivity`'s
     pipeline setup, or a headless variant that doesn't require the preview
     UI).
  3. Construct `LiveSlamProcessor` + pano capture source, start both.
  4. Set `activeSource = "insta360_live"`.
  5. `result(true)`.
- `stopLiveSlamSession`:
  1. Stop both frame sources.
  2. Return the same payload shape as `lastPayload()`
     (`trajectory`, `coordinates`, `imagePaths`, `metadata`,
     `source: "insta360_live"`).

`TrajectoryController.start()` should add `"insta360_live"` as a recognized
`requestedSource`, parallel to the existing `"insta360_slam"` and
`"orbslam3"` branches (`TrajectoryController.kt:114-126`).

### Phase 4 — Flutter integration

If Phases 0–3 preserve the existing method names (`startLiveSlamSession`,
`stopLiveSlamSession`, `onTrajectoryPoint`, `onVocabLoadStatus`,
`source: "insta360_live"`), **no Dart changes should be required** — verify
this is genuinely the case in `lib/src/features/home_screen.dart`'s handler
around lines 134, 183, 277, 312 before assuming so.

---

## Testing plan

1. Build and run in this prototype app first (per user's request — validate
   before touching the production app).
2. Record straight-line, L-shaped, and loop routes — same validation set as
   `android_insta360_slam_plan.md`.
3. Compare:
   - Android `insta360_live` trajectory vs. Android `insta360_slam` (offline)
     trajectory for the same route — sanity-check the live engine against the
     known-working offline path.
   - Android `insta360_live` vs. iOS `insta360_live` for a similar route —
     confirm comparable quality/drift between platforms.
4. Confirm live 360° images are produced during the walk (no post-walk
   download/export step), with the same naming/quality as offline
   `pano_NNNN_XXXXXXMS.jpg`.
5. Only after this validates: port the chosen engine (Phase 0 artifact),
   `LiveSlamProcessor`, pano capture source, and `MainActivity`/
   `TrajectoryController` wiring into the production app.

---

## Risks and mitigations

| Risk | Mitigation |
|---|---|
| ORB-SLAM3 Android JNI (Option A) is a large, open-ended native build effort | Time-box Option B investigation first; only commit to Option A if Insta360's native SLAM has no streaming variant |
| Android SDK may not expose raw per-frame pixel access during live preview | Fall back to `glReadPixels` on the existing GL pipeline; budget for the extra GPU/CPU cost of reading back two render targets (fisheye + stitched) per frame |
| Running two concurrent pipelines (fisheye + stitched) at live frame rates may be too slow on mid-range Android devices | Test on target hardware early; if too slow, drop stitched capture rate (it only needs to fire every ~0.45 distance units, not every frame) independent of the SLAM tracking rate |
| Vocabulary (139 MB) load time on Android may differ from iOS | Reuse the same "preload on camera connect" idle-time strategy; measure actual load time on test devices before assuming it fits the idle window |
| Camera disconnects mid-walk | Same as iOS: catch session errors, emit `onTrajectoryError`, return partial trajectory if >= 2 points exist |

---

## Files to create / modify

| File | Change |
|---|---|
| `android/app/src/main/cpp/orbslam3_jni.cpp` | (Option A only) Replace stub with real `track_monochrome_frame` JNI bridge |
| `android/app/src/main/kotlin/com/example/sitewalk/Orbslam3Engine.kt` | Extend with `trackFrame`/`reset`/vocab-preload API (Option A), or replace with a thin wrapper around `AlgoMonoSequenceStabilizerUtil`'s streaming API (Option B) |
| `android/app/src/main/kotlin/com/example/sitewalk/LiveSlamProcessor.kt` | New: live fisheye frame throttling, crop/resize, tracking, distance trigger |
| `android/app/src/main/kotlin/com/example/sitewalk/LivePanoCaptureSource.kt` | New: stitched frame buffering + JPEG capture on trigger |
| `android/app/src/main/kotlin/com/example/sitewalk/TrajectoryController.kt` | Add `"insta360_live"` source branch, `startLiveSlamSession`/`stopLiveSlamSession` |
| `android/app/src/main/kotlin/com/example/sitewalk/MainActivity.kt` | Add `"startLiveSlamSession"` / `"stopLiveSlamSession"` method channel cases |

The existing `"insta360_slam"` (offline) and `"orbslam3"` (offline stub)
paths stay untouched as fallbacks.

---

## Not in scope

- Changing the iOS implementation or `live_slam_plan.md`.
- Changing the trajectory data schema or backend API.
- Production app integration (separate follow-up once Android prototype is
  validated in this app).
