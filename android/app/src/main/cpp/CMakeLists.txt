cmake_minimum_required(VERSION 3.22)
project(sitewalk_orbslam3 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ORB-SLAM3 is intentionally optional here. The app must not silently fall back
# to an odometry proxy while reporting source="orbslam3"; Kotlin preflights this
# JNI flag and fails before recording if a real native build is not packaged.
#
# Expected future layout:
#   gradle -Porbslam3_root=/path/to/orb-slam3-android-build assembleDebug
# where the root contains ORB-SLAM3 headers and a native arm64-v8a library.
if(DEFINED ORB_SLAM3_ROOT_DIR)
    find_path(
        ORB_SLAM3_INCLUDE_DIR
        NAMES System.h
        HINTS
            "${ORB_SLAM3_ROOT_DIR}/include"
            "${ORB_SLAM3_ROOT_DIR}/ORB_SLAM3/include"
            "${ORB_SLAM3_ROOT_DIR}"
    )
    find_library(
        ORB_SLAM3_LIBRARY
        NAMES ORB_SLAM3 libORB_SLAM3 orbslam3 liborbslam3
        HINTS
            "${ORB_SLAM3_ROOT_DIR}/lib"
            "${ORB_SLAM3_ROOT_DIR}/lib/arm64-v8a"
            "${ORB_SLAM3_ROOT_DIR}/libs/arm64-v8a"
            "${ORB_SLAM3_ROOT_DIR}"
    )
endif()

add_library(sitewalk_orbslam3 SHARED orbslam3_jni.cpp)
target_link_libraries(sitewalk_orbslam3 PRIVATE android log)

if(ORB_SLAM3_INCLUDE_DIR AND ORB_SLAM3_LIBRARY)
    message(STATUS "[sitewalk] ORB-SLAM3 found: ${ORB_SLAM3_LIBRARY}")
    target_include_directories(sitewalk_orbslam3 PRIVATE "${ORB_SLAM3_INCLUDE_DIR}")
    target_link_libraries(sitewalk_orbslam3 PRIVATE "${ORB_SLAM3_LIBRARY}")
    target_compile_definitions(sitewalk_orbslam3 PRIVATE ORB_SLAM3_AVAILABLE=1)
else()
    message(STATUS "[sitewalk] ORB-SLAM3 not found - building availability stub")
endif()
