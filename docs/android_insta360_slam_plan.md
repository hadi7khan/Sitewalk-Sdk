# Android-First Insta360 SLAM Prototype

## Summary

Prototype 2 extracts a path from the Insta360 recording on Android using the
Insta360 Android SDK's offline SLAM/pose APIs. This is the first real
camera-video-derived trajectory path for Sitewalk, separate from Prototype 1's
phone ARCore/ARKit tracking.

Android is first because the bundled Android dependencies expose usable offline
pose classes such as `AlgoMonoSequenceStabilizerUtil.GetPoseInfoOffline` and
`SlamPoseInfo`. The iOS SDK headers currently expose camera control,
video/extra-info parsing, gyro data, and stabilizer APIs, but not an equivalent
public offline SLAM pose API.

## Why Not Gyro Only

Insta360 gyro metadata is useful for camera orientation and stabilization, but
gyro/accelerometer integration alone drifts quickly and does not reliably
recover indoor walking translation. Prototype 2 therefore uses the Android
video SLAM path when available instead of generating a synthetic motion proxy.

## How It Differs From ARCore/ARKit

- `arcore` / `arkit`: records phone pose live while the Insta360 camera records.
- `insta360_slam`: records the Insta360 video first, then runs offline analysis
  on the recorded media and returns camera-derived poses.

The Flutter method-channel API and exported JSON shape stay the same so the
debug preview and downstream comparison workflow can keep working.

## Current Scope

- Android supports `source: "insta360_slam"`.
- iOS returns `INSTA360_SLAM_UNSUPPORTED` for `insta360_slam` until an equivalent
  SDK path is confirmed.
- Prototype 1 remains in place for `arcore`, `arkit`, and future fallbacks.
- Live path preview during recording is out of scope; analysis happens after
  recording stops.

## Validation

- Record straight-line, L-shaped, and loop routes.
- Confirm the exported JSON has `source: "insta360_slam"` and a non-empty
  `trajectory`.
- Compare the debug preview against the walked route shape.
- Expect some drift, especially on loops, but the route should be visibly
  camera-derived rather than a phone AR trace.
