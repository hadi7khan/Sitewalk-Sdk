cmake_minimum_required(VERSION 3.22)
project(sitewalk_orbslam3 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# AGP's external native build always passes -DCMAKE_BUILD_TYPE=Debug for the
# app's debug Gradle variant (see build/.cxx/debug/.../compile_commands.json),
# which overrides any CMAKE_BUILD_TYPE default set here and compiles ORB-SLAM3
# at -O0 with Eigen asserts enabled. That is ~5-10x slower than the Release
# static lib iOS links, and is the reason live tracking on Android falls far
# behind its configured frame rate. Force optimization on the target directly
# so it applies regardless of which Gradle variant triggered the native build.

# ORB-SLAM3 is intentionally optional here. The app must not silently fall back
# to an odometry proxy while reporting source="orbslam3"; Kotlin preflights this
# JNI flag and fails before recording if a real native build is not packaged.
#
# Usage:
#   ./gradlew -p android assembleDebug -Porbslam3_root=/path/to/ORB_SLAM3
# where ORB_SLAM3_ROOT_DIR is a headless-patched checkout of UZ-SLAMLab/ORB_SLAM3
# (Thirdparty/DBoW2, Thirdparty/g2o, Thirdparty/Sophus, headless/{Viewer,MapDrawer}.cc,
# headless/pangolin/pangolin.h, and src/System.cc patched to remove boost::archive
# + OpenSSL MD5 usage). Eigen headers are expected at
# ${ORB_SLAM3_ROOT_DIR}/../eigen (sibling checkout, Eigen/Core).

add_library(sitewalk_orbslam3 SHARED orbslam3_jni.cpp sitewalk_orbslam3_android.cpp)
target_link_libraries(sitewalk_orbslam3 PRIVATE android log)

# Force optimization regardless of the Gradle variant's CMAKE_BUILD_TYPE (AGP
# pins this to Debug -> -O0 for `flutter run` debug builds, see comment below).
target_compile_options(sitewalk_orbslam3 PRIVATE -O3)
target_compile_definitions(sitewalk_orbslam3 PRIVATE NDEBUG)

if(DEFINED ORB_SLAM3_ROOT_DIR)
    find_path(
        ORB_SLAM3_INCLUDE_DIR
        NAMES System.h
        HINTS "${ORB_SLAM3_ROOT_DIR}/include"
        NO_CMAKE_FIND_ROOT_PATH
    )

    find_path(
        EIGEN3_INCLUDE_DIR
        NAMES Eigen/Core
        HINTS "${ORB_SLAM3_ROOT_DIR}/../eigen"
        NO_CMAKE_FIND_ROOT_PATH
    )

    find_path(
        BOOST_INCLUDE_DIR
        NAMES boost/serialization/serialization.hpp
        HINTS
            /opt/homebrew/opt/boost/include
            /usr/local/opt/boost/include
        NO_CMAKE_FIND_ROOT_PATH
    )

    # OpenCV headers + arm64-v8a .so extracted from the org.opencv:opencv:4.9.0
    # AAR (see android/.opencv_extract, gitignored).
    get_filename_component(SITEWALK_OPENCV_EXTRACT_DIR
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../../.opencv_extract" ABSOLUTE)

    find_path(
        OPENCV_INCLUDE_DIR
        NAMES opencv2/core.hpp
        HINTS "${SITEWALK_OPENCV_EXTRACT_DIR}/prefab/modules/opencv_java4/include"
        NO_CMAKE_FIND_ROOT_PATH
    )

    find_library(
        OPENCV_LIBRARY
        NAMES opencv_java4
        HINTS "${SITEWALK_OPENCV_EXTRACT_DIR}/jni/arm64-v8a"
        NO_CMAKE_FIND_ROOT_PATH
    )
endif()

if(ORB_SLAM3_INCLUDE_DIR AND EIGEN3_INCLUDE_DIR AND BOOST_INCLUDE_DIR AND OPENCV_INCLUDE_DIR AND OPENCV_LIBRARY)
    message(STATUS "[sitewalk] Building ORB-SLAM3 from source: ${ORB_SLAM3_ROOT_DIR}")

    set(ORB_SLAM3_SOURCES
        ${ORB_SLAM3_ROOT_DIR}/src/System.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Tracking.cc
        ${ORB_SLAM3_ROOT_DIR}/src/LocalMapping.cc
        ${ORB_SLAM3_ROOT_DIR}/src/LoopClosing.cc
        ${ORB_SLAM3_ROOT_DIR}/src/ORBextractor.cc
        ${ORB_SLAM3_ROOT_DIR}/src/ORBmatcher.cc
        ${ORB_SLAM3_ROOT_DIR}/src/FrameDrawer.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Converter.cc
        ${ORB_SLAM3_ROOT_DIR}/src/MapPoint.cc
        ${ORB_SLAM3_ROOT_DIR}/src/KeyFrame.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Atlas.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Map.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Optimizer.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Frame.cc
        ${ORB_SLAM3_ROOT_DIR}/src/KeyFrameDatabase.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Sim3Solver.cc
        ${ORB_SLAM3_ROOT_DIR}/src/ImuTypes.cc
        ${ORB_SLAM3_ROOT_DIR}/src/G2oTypes.cc
        ${ORB_SLAM3_ROOT_DIR}/src/CameraModels/Pinhole.cpp
        ${ORB_SLAM3_ROOT_DIR}/src/CameraModels/KannalaBrandt8.cpp
        ${ORB_SLAM3_ROOT_DIR}/src/OptimizableTypes.cpp
        ${ORB_SLAM3_ROOT_DIR}/src/MLPnPsolver.cpp
        ${ORB_SLAM3_ROOT_DIR}/src/GeometricTools.cc
        ${ORB_SLAM3_ROOT_DIR}/src/TwoViewReconstruction.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Config.cc
        ${ORB_SLAM3_ROOT_DIR}/src/Settings.cc
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/BowVector.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/FORB.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/FeatureVector.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/ScoringObject.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils/Random.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils/Timestamp.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_sba.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_six_dof_expmap.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_seven_dof_expmap.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/batch_stats.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/cache.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/estimate_propagator.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/factory.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_dijkstra.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_graph.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_graph_action.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/jacobian_workspace.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/marginal_covariance_cholesky.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/matrix_structure.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_factory.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_gauss_newton.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_levenberg.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_with_hessian.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimizable_graph.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/parameter.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/parameter_container.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel_factory.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel_impl.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/solver.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/sparse_optimizer.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/os_specific.c
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/property.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/string_tools.cpp
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/timeutil.cpp
        ${ORB_SLAM3_ROOT_DIR}/headless/MapDrawer.cc
        ${ORB_SLAM3_ROOT_DIR}/headless/Viewer.cc
    )

    target_sources(sitewalk_orbslam3 PRIVATE ${ORB_SLAM3_SOURCES})

    target_include_directories(sitewalk_orbslam3 PRIVATE
        ${ORB_SLAM3_ROOT_DIR}
        ${ORB_SLAM3_INCLUDE_DIR}
        ${ORB_SLAM3_ROOT_DIR}/include/CameraModels
        ${ORB_SLAM3_ROOT_DIR}/headless
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/Sophus
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types
        ${ORB_SLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff
        ${EIGEN3_INCLUDE_DIR}
        ${BOOST_INCLUDE_DIR}
        ${OPENCV_INCLUDE_DIR}
    )

    target_compile_definitions(sitewalk_orbslam3 PRIVATE
        ORB_SLAM3_AVAILABLE=1
        SITEWALK_ORBSLAM3_HAS_CORE=1
        COMPILEDWITHC14=1
        EIGEN_MPL2_ONLY=1
        ANDROID_HEADLESS=1
    )

    target_link_libraries(sitewalk_orbslam3 PRIVATE ${OPENCV_LIBRARY})

    message(STATUS "[sitewalk] ORB-SLAM3 include: ${ORB_SLAM3_INCLUDE_DIR}")
    message(STATUS "[sitewalk] Eigen include: ${EIGEN3_INCLUDE_DIR}")
    message(STATUS "[sitewalk] Boost include: ${BOOST_INCLUDE_DIR}")
    message(STATUS "[sitewalk] OpenCV include: ${OPENCV_INCLUDE_DIR}")
    message(STATUS "[sitewalk] OpenCV library: ${OPENCV_LIBRARY}")
else()
    message(STATUS "[sitewalk] ORB-SLAM3 source tree not found or incomplete - building availability stub")
endif()
