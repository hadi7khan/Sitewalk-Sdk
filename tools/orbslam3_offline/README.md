# ORB-SLAM3 Offline Proof Runner

This folder is for the desktop proof before any iOS/Android native port.

The runner takes a recorded Insta360 video, extracts a fixed-rate image sequence,
runs a local ORB-SLAM3 monocular executable, then converts ORB-SLAM3's TUM-format
trajectory into the Sitewalk JSON shape:

```json
{
  "source": "orbslam3_offline",
  "trajectory": [{ "tx": 0, "ty": 0, "tz": 0, "qx": 0, "qy": 0, "qz": 0, "qw": 1, "timestamp": 0 }],
  "coordinates": [{ "x": 0.5, "y": 0.5 }]
}
```

## What You Need First

Build ORB-SLAM3 on your Mac/Linux machine and make sure this executable exists:

```text
<ORB_SLAM3_ROOT>/Examples/Monocular/mono_tum
```

Official ORB-SLAM3 source:

```bash
git clone https://github.com/UZ-SLAMLab/ORB_SLAM3.git
```

ORB-SLAM3 build dependencies are native desktop packages such as OpenCV, Eigen,
Pangolin, and CMake. Build and dependency setup varies by machine, so this runner
does not vendor ORB-SLAM3 itself.

## Run

```bash
python3 tools/orbslam3_offline/run_orbslam3_offline.py \
  --video /path/to/insta360-video.mp4 \
  --orbslam-root /path/to/ORB_SLAM3 \
  --settings tools/orbslam3_offline/insta360_perspective_monocular.yaml \
  --fps 10 \
  --work-dir /tmp/sitewalk-orbslam3-run \
  --output /tmp/sitewalk-orbslam3-trajectory.json
```

## Important Limits

- This first proof uses monocular ORB-SLAM3. Monocular scale is arbitrary and can
  drift. Compare shape first, not absolute meters.
- The settings YAML is a placeholder for a dewarped/perspective view. Replace the
  camera intrinsics after calibration.
- Raw equirectangular 360 frames are not ideal ORB-SLAM3 input. The better next
  step is to export/dewarp a stable perspective view and calibrate that virtual
  camera.
