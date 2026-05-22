#!/usr/bin/env python3
"""Camera calibration for ORB-SLAM3 YAML files.

Supports two modes:
  --model pinhole   → OpenCV standard calibration → PinHole YAML params
  --model fisheye   → OpenCV fisheye calibration  → KannalaBrandt8 YAML params

Usage:
  # Fisheye (360 dual-fisheye, one lens extracted):
  python3 tools/calibrate_camera.py \\
      --video /path/to/checkerboard_360.mp4 \\
      --model fisheye \\
      --board-cols 9 --board-rows 6 --square-mm 30

  # Perspective (single-lens MP4):
  python3 tools/calibrate_camera.py \\
      --video /path/to/checkerboard_singlelens.mp4 \\
      --model pinhole \\
      --board-cols 9 --board-rows 6 --square-mm 30
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

import cv2
import numpy as np


# ──────────────────────────────────────────────────────────────────────────────
# Argument parsing
# ──────────────────────────────────────────────────────────────────────────────

def parse_args() -> argparse.Namespace:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--video", required=True, type=Path, help="Calibration video file")
    p.add_argument("--model", required=True, choices=["pinhole", "fisheye"],
                   help="Camera model: pinhole (perspective) or fisheye (KB8)")
    p.add_argument("--board-cols", type=int, default=9,
                   help="Number of inner corners along the long side (default: 9)")
    p.add_argument("--board-rows", type=int, default=6,
                   help="Number of inner corners along the short side (default: 6)")
    p.add_argument("--square-mm", type=float, default=30.0,
                   help="Checkerboard square size in millimetres (default: 30)")
    p.add_argument("--fps", type=float, default=2.0,
                   help="Frames per second to sample from the video (default: 2)")
    p.add_argument("--crop-half", choices=["left", "right", "top", "bottom"], default=None,
                   help="For dual-fisheye 360 video: crop one lens before calibrating")
    p.add_argument("--resize", type=int, default=640,
                   help="Resize the (cropped) frame to this width before detection (default: 640)")
    p.add_argument("--min-frames", type=int, default=20,
                   help="Minimum detected frames required (default: 20)")
    return p.parse_args()


# ──────────────────────────────────────────────────────────────────────────────
# Frame extraction
# ──────────────────────────────────────────────────────────────────────────────

def extract_frames(video: Path, fps: float, crop_half: str | None, resize_width: int) -> list[np.ndarray]:
    cap = cv2.VideoCapture(str(video))
    if not cap.isOpened():
        sys.exit(f"Cannot open video: {video}")

    video_fps = cap.get(cv2.CAP_PROP_FPS) or 30.0
    step = max(1, int(round(video_fps / fps)))
    frames: list[np.ndarray] = []
    idx = 0

    while True:
        ret, frame = cap.read()
        if not ret:
            break
        if idx % step == 0:
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)

            # Crop one fisheye lens from a dual-fisheye 360 frame
            if crop_half:
                h, w = gray.shape
                if crop_half == "left":
                    gray = gray[:, : w // 2]
                    square = min(gray.shape[0], gray.shape[1])
                    gray = gray[:square, :square]
                elif crop_half == "right":
                    gray = gray[:, w // 2 :]
                    square = min(gray.shape[0], gray.shape[1])
                    gray = gray[:square, :square]
                elif crop_half == "top":
                    gray = gray[: h // 2, :]
                    square = min(gray.shape[0], gray.shape[1])
                    gray = gray[:square, :square]
                elif crop_half == "bottom":
                    gray = gray[h // 2 :, :]
                    square = min(gray.shape[0], gray.shape[1])
                    gray = gray[:square, :square]

            # Resize for faster corner detection
            if resize_width > 0 and gray.shape[1] != resize_width:
                scale = resize_width / gray.shape[1]
                new_h = int(gray.shape[0] * scale)
                gray = cv2.resize(gray, (resize_width, new_h), interpolation=cv2.INTER_AREA)

            frames.append(gray)
        idx += 1

    cap.release()
    print(f"Extracted {len(frames)} candidate frames from {video.name}")
    return frames


# ──────────────────────────────────────────────────────────────────────────────
# Corner detection
# ──────────────────────────────────────────────────────────────────────────────

def detect_corners(
    frames: list[np.ndarray],
    board_size: tuple[int, int],
    square_mm: float,
) -> tuple[list[np.ndarray], list[np.ndarray], tuple[int, int]]:
    objp = np.zeros((board_size[0] * board_size[1], 3), np.float32)
    objp[:, :2] = np.mgrid[0 : board_size[0], 0 : board_size[1]].T.reshape(-1, 2)
    objp *= square_mm

    obj_points: list[np.ndarray] = []
    img_points: list[np.ndarray] = []
    img_size: tuple[int, int] | None = None

    criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 30, 0.001)
    flags = cv2.CALIB_CB_ADAPTIVE_THRESH + cv2.CALIB_CB_NORMALIZE_IMAGE

    detected = 0
    for i, frame in enumerate(frames):
        ret, corners = cv2.findChessboardCorners(frame, board_size, flags)
        if ret:
            corners_refined = cv2.cornerSubPix(frame, corners, (11, 11), (-1, -1), criteria)
            obj_points.append(objp)
            img_points.append(corners_refined)
            if img_size is None:
                img_size = (frame.shape[1], frame.shape[0])
            detected += 1
            if detected % 5 == 0:
                print(f"  Detected board in {detected} frames so far (checked {i+1}/{len(frames)})")

    print(f"Board detected in {detected}/{len(frames)} frames")
    if img_size is None:
        img_size = (frames[0].shape[1], frames[0].shape[0])
    return obj_points, img_points, img_size


# ──────────────────────────────────────────────────────────────────────────────
# Calibration
# ──────────────────────────────────────────────────────────────────────────────

def calibrate_pinhole(
    obj_points: list[np.ndarray],
    img_points: list[np.ndarray],
    img_size: tuple[int, int],
) -> dict:
    ret, K, dist, _, _ = cv2.calibrateCamera(obj_points, img_points, img_size, None, None)
    fx, fy = float(K[0, 0]), float(K[1, 1])
    cx, cy = float(K[0, 2]), float(K[1, 2])
    k1, k2, p1, p2 = float(dist[0, 0]), float(dist[0, 1]), float(dist[0, 2]), float(dist[0, 3])
    k3 = float(dist[0, 4]) if dist.shape[1] > 4 else 0.0
    print(f"\nReprojection RMS error: {ret:.4f} px  (< 1.0 is good, < 0.5 is excellent)")
    return {"fx": fx, "fy": fy, "cx": cx, "cy": cy,
            "k1": k1, "k2": k2, "p1": p1, "p2": p2, "k3": k3,
            "width": img_size[0], "height": img_size[1], "rms": ret}


def calibrate_fisheye(
    obj_points: list[np.ndarray],
    img_points: list[np.ndarray],
    img_size: tuple[int, int],
) -> dict:
    # Reshape for OpenCV fisheye API
    obj_pts = [o.reshape(-1, 1, 3) for o in obj_points]
    img_pts = [i.reshape(-1, 1, 2) for i in img_points]

    K = np.zeros((3, 3))
    D = np.zeros((4, 1))
    flags = (cv2.fisheye.CALIB_RECOMPUTE_EXTRINSIC
             | cv2.fisheye.CALIB_CHECK_COND
             | cv2.fisheye.CALIB_FIX_SKEW)
    ret, K, D, _, _ = cv2.fisheye.calibrate(obj_pts, img_pts, img_size, K, D, flags=flags)
    fx, fy = float(K[0, 0]), float(K[1, 1])
    cx, cy = float(K[0, 2]), float(K[1, 2])
    k1, k2, k3, k4 = float(D[0]), float(D[1]), float(D[2]), float(D[3])
    print(f"\nReprojection RMS error: {ret:.4f} px  (< 1.0 is good, < 0.5 is excellent)")
    return {"fx": fx, "fy": fy, "cx": cx, "cy": cy,
            "k1": k1, "k2": k2, "k3": k3, "k4": k4,
            "width": img_size[0], "height": img_size[1], "rms": ret}


# ──────────────────────────────────────────────────────────────────────────────
# YAML output
# ──────────────────────────────────────────────────────────────────────────────

def print_yaml_pinhole(r: dict) -> None:
    print("\n" + "=" * 60)
    print("Paste these values into ios/Orbslam3/Config/insta360_perspective_monocular.yaml")
    print("=" * 60)
    print(f"Camera1.fx: {r['fx']:.4f}")
    print(f"Camera1.fy: {r['fy']:.4f}")
    print(f"Camera1.cx: {r['cx']:.4f}")
    print(f"Camera1.cy: {r['cy']:.4f}")
    print(f"Camera1.k1: {r['k1']:.6f}")
    print(f"Camera1.k2: {r['k2']:.6f}")
    print(f"Camera1.p1: {r['p1']:.6f}")
    print(f"Camera1.p2: {r['p2']:.6f}")
    print(f"Camera1.k3: {r['k3']:.6f}")
    print(f"Camera.width: {r['width']}")
    print(f"Camera.height: {r['height']}")
    print(f"# Calibration RMS reprojection error: {r['rms']:.4f} px")
    print("=" * 60)


def print_yaml_fisheye(r: dict) -> None:
    print("\n" + "=" * 60)
    print("Paste these values into ios/Orbslam3/Config/insta360_x5_fisheye.yaml")
    print("=" * 60)
    print(f"Camera1.fx: {r['fx']:.4f}")
    print(f"Camera1.fy: {r['fy']:.4f}")
    print(f"Camera1.cx: {r['cx']:.4f}")
    print(f"Camera1.cy: {r['cy']:.4f}")
    print(f"Camera1.k1: {r['k1']:.6f}")
    print(f"Camera1.k2: {r['k2']:.6f}")
    print(f"Camera1.k3: {r['k3']:.6f}")
    print(f"Camera1.k4: {r['k4']:.6f}")
    print(f"Camera.width: {r['width']}")
    print(f"Camera.height: {r['height']}")
    print(f"# Calibration RMS reprojection error: {r['rms']:.4f} px")
    print("=" * 60)


# ──────────────────────────────────────────────────────────────────────────────
# Main
# ──────────────────────────────────────────────────────────────────────────────

def main() -> None:
    args = parse_args()

    if not args.video.exists():
        sys.exit(f"Video not found: {args.video}")

    board_size = (args.board_cols, args.board_rows)

    print(f"Model:       {args.model}")
    print(f"Board:       {args.board_cols}×{args.board_rows} inner corners, {args.square_mm} mm squares")
    print(f"Crop half:   {args.crop_half or 'none'}")
    print(f"Resize to:   {args.resize}px wide")
    print()

    frames = extract_frames(args.video, args.fps, args.crop_half, args.resize)
    if len(frames) < 5:
        sys.exit("Too few frames extracted — check that the video path is correct.")

    print(f"\nDetecting {args.board_cols}×{args.board_rows} checkerboard corners...")
    obj_points, img_points, img_size = detect_corners(frames, board_size, args.square_mm)

    if len(obj_points) < args.min_frames:
        sys.exit(
            f"Only {len(obj_points)} frames with detected board — need at least {args.min_frames}.\n"
            "Tips:\n"
            "  • Use better lighting (avoid glare on the checkerboard)\n"
            "  • Move slower so the board isn't blurry\n"
            "  • Use a larger checkerboard or smaller squares\n"
            "  • Lower --fps to sample more frames (try --fps 1)"
        )

    print(f"\nRunning {args.model} calibration on {len(obj_points)} frames...")
    if args.model == "pinhole":
        result = calibrate_pinhole(obj_points, img_points, img_size)
        print_yaml_pinhole(result)
    else:
        result = calibrate_fisheye(obj_points, img_points, img_size)
        print_yaml_fisheye(result)

    if result["rms"] > 1.5:
        print("\nWarning: RMS error > 1.5 px — calibration quality is low.")
        print("Try: more frames, better lighting, slower camera movement, full board visible.")
    elif result["rms"] < 0.5:
        print("\nExcellent calibration quality.")
    else:
        print("\nGood calibration quality.")


if __name__ == "__main__":
    main()
