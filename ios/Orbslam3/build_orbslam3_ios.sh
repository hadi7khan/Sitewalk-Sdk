#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"

: "${ORBSLAM3_ROOT_DIR:?Set ORBSLAM3_ROOT_DIR=/path/to/patched/ORB_SLAM3}"
: "${OPENCV_IOS_DIR:?Set OPENCV_IOS_DIR=/path/to/OpenCV.xcframework or OpenCV iOS build}"
BUILD_SIMULATOR="${BUILD_SIMULATOR:-0}"

configure_and_build() {
  local sdk="$1"
  local build_subdir="${BUILD_DIR}/${sdk}"

  cmake -S "${SCRIPT_DIR}" -B "${build_subdir}" \
    -G Xcode \
    -DCMAKE_SYSTEM_NAME=iOS \
    -DCMAKE_OSX_SYSROOT="${sdk}" \
    -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DCMAKE_XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH=NO \
    -DCMAKE_BUILD_TYPE=Release \
    -DORBSLAM3_ROOT_DIR="${ORBSLAM3_ROOT_DIR}" \
    -DOPENCV_IOS_DIR="${OPENCV_IOS_DIR}" \
    ${EIGEN3_INCLUDE_DIR:+-DEIGEN3_INCLUDE_DIR="${EIGEN3_INCLUDE_DIR}"} \
    ${BOOST_INCLUDE_DIR:+-DBOOST_INCLUDE_DIR="${BOOST_INCLUDE_DIR}"} \
    ${ORBSLAM3_LIBRARY:+-DORBSLAM3_LIBRARY="${ORBSLAM3_LIBRARY}"} \
    ${DBOW2_LIBRARY:+-DDBOW2_LIBRARY="${DBOW2_LIBRARY}"} \
    ${G2O_LIBRARY:+-DG2O_LIBRARY="${G2O_LIBRARY}"}

  cmake --build "${build_subdir}" --config Release --target sitewalk_orbslam3_ios
}

configure_and_build iphoneos
if [[ "$BUILD_SIMULATOR" == "1" ]]; then
  configure_and_build iphonesimulator
fi

DEVICE_LIB="${BUILD_DIR}/iphoneos/Release-iphoneos/libsitewalk_orbslam3_ios.a"
SIM_LIB="${BUILD_DIR}/iphonesimulator/Release-iphonesimulator/libsitewalk_orbslam3_ios.a"
XCFRAMEWORK="${BUILD_DIR}/sitewalk_orbslam3_ios.xcframework"

rm -rf "${XCFRAMEWORK}"
if [[ "$BUILD_SIMULATOR" == "1" ]]; then
  xcodebuild -create-xcframework \
    -library "${DEVICE_LIB}" -headers "${SCRIPT_DIR}/include" \
    -library "${SIM_LIB}" -headers "${SCRIPT_DIR}/include" \
    -output "${XCFRAMEWORK}"
else
  xcodebuild -create-xcframework \
    -library "${DEVICE_LIB}" -headers "${SCRIPT_DIR}/include" \
    -output "${XCFRAMEWORK}"
fi

echo "Built:"
echo "  ${DEVICE_LIB}"
if [[ "$BUILD_SIMULATOR" == "1" ]]; then
  echo "  ${SIM_LIB}"
fi
echo "  ${XCFRAMEWORK}"
echo
echo "Link the Runner target with the generated xcframework, OpenCV, ORB-SLAM3, DBoW2,"
echo "g2o, libc++.tbd, and Accelerate.framework, then define SITEWALK_ORBSLAM3_AVAILABLE=1."
