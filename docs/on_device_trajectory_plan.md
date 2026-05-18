# On-Device Trajectory Prototypes

## Decision Notes

Two product decisions were chosen before implementation:

- Platform priority: **Both Android and iOS**.
- Prototype 1 pose source: **ARCore/ARKit**.

The other pose-source options were:

- **Phone IMU only**: simpler, but not good enough for indoor path extraction because accelerometer/gyro integration drifts quickly and does not reliably produce translation.
- **XRSLAM immediately**: closer to the long-term SLAM engine, but much higher integration risk before proving the app workflow.

Best choice for Sitewalk right now: **ARCore/ARKit first, XRSLAM second**. ARCore/ARKit gives a fast, native 6DoF trajectory while the Insta360 camera records. Once recording-to-trajectory-to-floor-plan-preview works, XRSLAM can replace the pose engine behind the same method-channel interface.

## Prototype 1: ARCore/ARKit Trajectory

Goal: prove an app-only capture workflow that records a local trajectory while the Insta360 records video.

Implementation:

- Start native trajectory capture immediately before `startRecording`.
- Stop native trajectory capture immediately after `stopRecording`.
- Android uses ARCore pose tracking.
- iOS uses ARKit `ARSession` world tracking.
- Store samples in the backend-compatible shape:

```json
{
  "tx": 0.0,
  "ty": 0.0,
  "tz": 0.0,
  "qx": 0.0,
  "qy": 0.0,
  "qz": 0.0,
  "qw": 1.0,
  "timestamp": 1778495302.73727
}
```

- Convert pose samples into normalized floor-plan `coordinates` using the first approximation: project `tx/tz` to 2D and normalize to `0..1`.
- Show a debug path preview in Flutter.
- Export the captured trajectory as JSON for comparison with backend output.

## Prototype 2: Android-First Insta360 SLAM

The next prototype is Android-first path extraction from the recorded Insta360
video using the bundled Android SDK's offline SLAM/pose APIs. See
[`android_insta360_slam_plan.md`](android_insta360_slam_plan.md) for the
implementation plan and validation checklist.

## Future Prototype: XRSLAM Engine

Goal: use XRSLAM as a future native pose source without changing Flutter or backend-facing JSON.

Implementation:

- Keep the same method-channel API:
  - `startTrajectorySession({captureId, source})`
  - `stopTrajectorySession()`
  - `getLastTrajectory()`
  - `exportLastTrajectory()`
- Add `source: "xrslam"` once XRSLAM native binaries are vendored.
- Android integration path: CMake/NDK + JNI wrapper.
- iOS integration path: native framework/static library + Swift/Objective-C++ bridge.
- Feed synchronized camera frames plus IMU to XRSLAM.
- Return poses in the same schema as Prototype 1.
- Fall back to ARCore/ARKit if XRSLAM is unavailable or tracking fails.

## Validation

- Verify recording produces a non-empty trajectory JSON on Android and iOS devices.
- Walk a straight line, L-shape, and loop; compare the debug path preview with the real movement.
- Confirm timestamps align with recording start/stop.
- Compare app-generated `coordinates` against backend output from the same capture.
- For XRSLAM, compare drift and path continuity against ARCore/ARKit on the same route.

## Current Known Limitation

The first path conversion is approximate. It does not yet include floor-plan calibration, rotation, scale, manual anchoring, or loop-closure correction.
