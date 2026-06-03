# Live SLAM + 360° Image Extraction Plan

## Problem statement

Current flow: record video → download to phone (~2–8 GB, 1–5 min wait) → run ORB-SLAM3 offline → extract 360° images from downloaded video.

Target flow: start walk → live SLAM on camera preview stream → distance-triggered 360° images stitched in real-time → walk ends → result ready immediately, no download ever needed.

---

## SDK primitives

The Insta360 SDK provides two pluggables that both attach to the same `INSCameraMediaSession`:

| Class | What it delivers | How |
|---|---|---|
| `INSCameraFishEyeOutput` | Raw dual-fisheye `CVPixelBufferRef` per frame | `INSCameraAVOutputDelegate.avOutput:didOutputVideoFrame:` |
| `INSCameraFlatPanoOutput` | **Stitched equirectangular** `CVPixelBufferRef` per frame (GPU, real-time) | Same delegate, same pixel format |

Both implement `INSCameraMediaPluggable` — they plug into a single `INSCameraMediaSession` simultaneously with no conflict. The same session can drive the on-screen preview (`INSCameraPreviewPlayer`) and both outputs at the same time.

**This means:**
- SLAM input: raw fisheye Y-plane from `INSCameraFishEyeOutput` (same luma extraction logic as the offline processor, no changes needed there)
- 360° images: stitched equirectangular frames from `INSCameraFlatPanoOutput` captured at distance-based intervals — identical quality path to the current `INSExportSimplify` output, but live

---

## Architecture

```
INSCameraMediaSession (live preview, already running during walk)
  │
  ├── INSCameraPreviewPlayer      ← on-screen preview (existing)
  │
  ├── INSCameraFishEyeOutput      ← NEW: raw fisheye frames
  │     │   (delegate → background queue)
  │     └── Orbslam3LiveProcessor
  │           • throttle to 10 fps
  │           • crop first lens → 640×640 (same as offline)
  │           • session.track_monochrome_frame()
  │           • emit onTrajectoryPoint to Flutter in real-time
  │           • when distance >= 0.45 units → trigger image save
  │
  └── INSCameraFlatPanoOutput     ← NEW: stitched equirectangular
        (outputWidth=4096, outputHeight=2048, BGRA)
        • keep latest CVPixelBufferRef retained under a lock
        • when triggered by Orbslam3LiveProcessor → save buffered
          frame to JPEG at same quality as offline (0.86)
```

---

## Image extraction — live vs. offline comparison

| | Current (offline) | Proposed (live) |
|---|---|---|
| Source | Downloaded video file (full 5760×2880 recording) | Live preview stream (960×480 or 1920×960 typical) |
| Stitching | `INSExportSimplify` re-encodes full video → equirectangular MP4 → extract frames | `INSCameraFlatPanoOutput` stitches on GPU per-frame in real-time |
| Output size | 4096×2048 JPEG | 4096×2048 JPEG (upsampled from preview res) |
| Image quality | Higher (full recording resolution source) | Slightly lower (live preview is lower resolution) |
| Timing | Available 2–10 min after walk ends | Available during the walk, fully ready when walk ends |
| Download required | Yes (2–8 GB video) | No |
| Distance-based selection | `imageTimestampsFromTrajectory` post-hoc | Real-time, triggered when `trajectoryDistance` crosses 0.45 |

**Recommendation:** Accept the quality tradeoff. For the sitewalk use case (navigating a building/space) the live-preview-stitched images are more than sufficient — the X5 live stream at 960×480 dual-fisheye stitches to a visually clean 4096×2048 equirectangular. The real-world gain (no 5-minute download wait, no storage churn) far outweighs the resolution difference from the source.

---

## Implementation plan

### Phase 0 — Vocabulary pre-load (prerequisite, most critical)

**When to load: on camera connect, not on start recording.**

The 139 MB ORBvoc.txt takes several minutes to load on first use. The worst possible moment to load it is when the user taps "Start Recording" — they're ready to walk, camera in hand, and they'd stare at a spinner for 2–3 minutes before anything happens.

The right moment is `onCameraConnected`. Between connecting and tapping Start Recording there is always 30–90 seconds of natural idle time (checking battery, switching to Video mode, navigating the UI). That time absorbs most or all of the load transparently.

**Flow:**
```
onCameraConnected fires in Swift
  → fire background Thread (8 MB stack): preloadVocabularyAsync()
  → notifyFlutter("onVocabLoadStatus", "loading")
  → when done: notifyFlutter("onVocabLoadStatus", "ready")

Flutter onCameraConnected handler
  → show small "Preparing SLAM engine..." chip in trajectory status row
  → does NOT disable the Start Recording button

user taps Start Recording
  → if vocab ready (normal case): startLiveSlamSession + startRecording immediately
  → if still loading (rare — first ever use + user taps immediately):
       disable button with spinner + "SLAM engine loading..."
       as soon as onVocabLoadStatus:"ready" arrives → automatically proceed
```

- After the first successful load the vocabulary stays in `_cachedSession` for the app's lifetime. Subsequent walks call `reset()` on the existing session — instant, no reload.
- If vocab load fails (file missing, out of memory): emit `onVocabLoadStatus:"error:<msg>"`, fall back to ARKit, show snackbar.

**Native change:** expose on `Orbslam3OfflineProcessor`:
```objc
- (void)preloadVocabularyAsync:(nullable void(^)(BOOL ready, NSError *_Nullable error))completion;
```
This creates a `MonocularSession` with the default vocab + fisheye settings paths and stores it in `_cachedSession`. No-op if a session is already cached and open.

### Phase 1 — `Orbslam3LiveProcessor` (native iOS, new file)

New file: `ios/Runner/Orbslam3LiveProcessor.mm` + `Orbslam3LiveProcessor.h`

```objc
@interface Orbslam3LiveProcessor : NSObject <INSCameraAVOutputDelegate>

- (instancetype)initWithChannel:(FlutterMethodChannel *)channel
                      processor:(Orbslam3OfflineProcessor *)processor;

- (void)startWithCaptureId:(NSString *)captureId
               settingsPath:(nullable NSString *)settingsPath;
- (NSDictionary *)stop;  // returns trajectory + imagePaths payload

@end
```

Internal logic:
1. On `avOutput:didOutputVideoFrame:` (called on background queue):
   - Throttle: skip frames until `timestamp >= nextSampleTimestamp` (10 fps target)
   - Lock pixel buffer Y-plane
   - Crop first lens to square → resize to 640×640 (same code as `Orbslam3OfflineProcessor`)
   - Call `session.track_monochrome_frame()`
   - If tracked: record pose, compute running `trajectoryDistance`
   - If distance since last image >= `SitewalkImageExtractionDistance` (0.45): set `_pendingImageCapture = YES`
   - Emit `onTrajectoryPoint` to Flutter with the pose (same as ARKit does)

2. Image save is decoupled (see Phase 2).

3. On `stop`: call `session.shutdown()` or keep alive for reuse, return trajectory + normalized coordinates + imagePaths.

### Phase 2 — `INSCameraFlatPanoOutput` image capture

Add a `INSCameraFlatPanoOutput` instance alongside the fisheye output in the same `INSCameraMediaSession`.

```objc
_flatPanoOutput = [[INSCameraFlatPanoOutput alloc]
    initWithOutputWidth:4096 outputHeight:2048];
_flatPanoOutput.outputPixelFormat = kCVPixelFormatType_32BGRA;
_flatPanoOutput.enableGyroStabilization = YES;
[_mediaSession plug:_flatPanoOutput];
[_flatPanoOutput setDelegate:self onDispatchQueue:_imageQueue];
```

In `avOutput:didOutputVideoFrame:` for the flat pano output:
- Always retain a reference to the latest `CVPixelBufferRef` under a lock (replace previous, CFRetain/CFRelease).
- When `_pendingImageCapture == YES`: clear the flag, snapshot the retained buffer → `CGImage` → JPEG → save to disk.

```objc
// called from imageQueue when _pendingImageCapture fires
- (void)saveCurrentPanoFrame:(CVPixelBufferRef)pixelBuffer timestamp:(NSTimeInterval)ts {
    CGImageRef cgImage = [self cgImageFromPixelBuffer:pixelBuffer];
    // write JPEG at quality 0.86 (SitewalkExtractedImageJpegQuality)
    // filename: pano_NNNN_XXXXXXMS.jpg (same naming as offline)
    // add to _imageSamples array
}
```

Note: `kCVPixelFormatType_32BGRA` → `CGBitmapContextCreate` with `kCGBitmapByteOrder32Big | kCGImageAlphaNoneSkipFirst` avoids a color conversion. The same readability check (`isReadableJpegAtURL:width:height:`) should be applied.

### Phase 3 — `INSCameraMediaSession` lifecycle in `Insta360CameraController`

Currently `openLivePreview` / `closeLivePreview` are stubs (`result(true)`). Replace them:

```swift
case "startLiveSlamSession":
    startLiveSlamSession(call.arguments as? [String: Any], result: result)
case "stopLiveSlamSession":
    stopLiveSlamSession(call.arguments as? [String: Any], result: result)
```

`startLiveSlamSession`:
1. Create `INSCameraMediaSession`
2. Create `INSCameraPreviewPlayer` (for on-screen preview, optional but good UX)
3. Create `INSCameraFishEyeOutput` + `INSCameraFlatPanoOutput`
4. Create `Orbslam3LiveProcessor`, wire delegates
5. `[mediaSession plug:...]` all outputs
6. `[mediaSession startRunningWithCompletion:]`
7. Call `liveProcessor.startWithCaptureId:settingsPath:`
8. Return `result(true)`

`stopLiveSlamSession`:
1. `liveProcessor.stop` → returns payload
2. `[mediaSession stopRunningWithCompletion:]`
3. `[mediaSession unplugAll]`
4. Return payload to Flutter (same shape as offline: `trajectory`, `coordinates`, `imagePaths`, `imageSamples`, `metadata`)

### Phase 4 — Flutter / Dart integration

In `camera_screen.dart` / `home_screen.dart`, the walk flow becomes:

```
connectCamera
  → onCameraConnected fires
  → background: preloadVocabularyAsync (show "Preparing SLAM..." if still loading)

user taps "Start Walk"
  → if vocab not ready: wait (show spinner, max 10s)
  → startLiveSlamSession(captureId, source: "insta360_live")
  → onTrajectoryPoint events stream in → update live path preview

user taps "Stop Walk"
  → stopLiveSlamSession()
  → result contains trajectory + imagePaths (ready immediately)
  → navigate to results screen
```

The `source` field in the payload will be `"insta360_live"` so the backend and UI can distinguish it.

No changes needed to the trajectory/results screens — the payload shape is identical to the offline SLAM output.

**Vocab state machine in Flutter (`home_screen.dart`):**

Add `_vocabReady = false` / `_vocabLoading = false` state fields. Wire to the new `onVocabLoadStatus` platform event:

```dart
case 'onVocabLoadStatus':
  final status = call.arguments?.toString() ?? '';
  setState(() {
    _vocabLoading = status == 'loading';
    _vocabReady   = status == 'ready';
    if (_vocabLoading) _trajectoryStatus = 'Preparing SLAM engine...';
    if (_vocabReady)   _trajectoryStatus = 'Ready';
  });
  // if user was waiting on vocab to start recording, proceed now
  if (_vocabReady && _pendingRecordStart) {
    _pendingRecordStart = false;
    _proceedToRecord();
  }
  break;
```

Start Recording button:
```dart
onPressed: _isConnected && !_isRecording && !_isStartingRecording
    ? _startRecording
    : null,
// label changes to 'Loading SLAM...' when _vocabLoading && _pendingRecordStart
```

---

## Risks and mitigations

| Risk | Mitigation |
|---|---|
| Live preview resolution (960×480) limits SLAM feature count | Test with X5 before committing. If tracking is poor, request higher preview resolution via `expectedVideoResolution` (e.g., `INSVideoResolution1080P30` maps to ~1920×960 dual-fisheye) |
| ORB-SLAM3 initialization requires several frames with enough parallax | Same as offline — the SLAM session returns `tracked=false` until initialized. Emit "Initializing..." status to Flutter. |
| `INSCameraFlatPanoOutput` frame is slightly behind SLAM pose | The distance trigger fires based on the SLAM pose; the flat pano frame saved is the most recent delivered frame (typically < 100ms lag at 30fps). Acceptable for 360° image capture. |
| `CVPixelBufferRef` retain/release threading | Always CFRetain before storing, CFRelease on replace. Use a dedicated serial `_imageQueue` for all pano frame writes. |
| Memory pressure holding 4096×2048 BGRA buffers | Only one buffer retained at a time (latest frame). ~32 MB peak. Acceptable. |
| Camera disconnects mid-walk | `INSCameraMediaSession` fires error; catch and emit `onTrajectoryError`. If trajectory has >= 2 points, still return partial result. |
| `INSCameraFlatPanoOutput` stitching offset may not auto-detect model | Set `stitchingInfo` from `INSCameraManager.shared().currentCamera.settings` if available, same as `INSExportSimplify` does internally. |

---

## Files to create / modify

| File | Change |
|---|---|
| `ios/Runner/Orbslam3LiveProcessor.h` | New: live processor header |
| `ios/Runner/Orbslam3LiveProcessor.mm` | New: live processor implementation |
| `ios/Runner/Orbslam3OfflineProcessor.h` | Add `preloadVocabularyAsync:` declaration |
| `ios/Runner/Orbslam3OfflineProcessor.mm` | Add `preloadVocabularyAsync:` implementation (thin wrapper around existing cached session logic) |
| `ios/Runner/AppDelegate.swift` | Add `startLiveSlamSession` / `stopLiveSlamSession` handlers; wire `Orbslam3LiveProcessor`; trigger vocab preload on `onCameraConnected` |
| `lib/src/screens/camera_screen.dart` | Replace download→process flow with `startLiveSlamSession` / `stopLiveSlamSession`; show "Preparing SLAM..." during vocab load |

The offline `processVideoAtPath:` path stays untouched — it remains the fallback if the user has an existing downloaded video or if live SLAM fails.

---

## Not in scope

- Recording a backup video during the live walk (could be added later via `INSFlatMp4Recorder`)
- Android (separate effort)
- Changing the trajectory data schema or backend API
