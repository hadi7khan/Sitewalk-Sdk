cmake_minimum_required(VERSION 3.22)
project(sitewalk_orbslam3_ios LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(ORBSLAM3_ROOT_DIR "" CACHE PATH "Path to a patched headless ORB-SLAM3 checkout")
set(ORBSLAM3_LIBRARY "" CACHE FILEPATH "Path to libORB_SLAM3.a for the selected SDK/architecture")
set(DBOW2_LIBRARY "" CACHE FILEPATH "Path to libDBoW2.a for the selected SDK/architecture")
set(G2O_LIBRARY "" CACHE FILEPATH "Path to libg2o.a for the selected SDK/architecture")
set(OPENCV_IOS_DIR "" CACHE PATH "Path to OpenCV iOS package or OpenCV.xcframework")
set(EIGEN3_INCLUDE_DIR "" CACHE PATH "Path to Eigen headers")
set(BOOST_INCLUDE_DIR "" CACHE PATH "Path to Boost headers")
option(SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE "Compile ORB-SLAM3, DBoW2, and g2o sources into the iOS static library" ON)

if(NOT ORBSLAM3_ROOT_DIR)
  message(FATAL_ERROR "Set -DORBSLAM3_ROOT_DIR=/path/to/ORB_SLAM3 headless iOS build")
endif()

find_path(ORBSLAM3_INCLUDE_DIR
  NAMES System.h
  HINTS
    "${ORBSLAM3_ROOT_DIR}/include"
    "${ORBSLAM3_ROOT_DIR}"
  NO_CMAKE_FIND_ROOT_PATH
)

if(NOT ORBSLAM3_INCLUDE_DIR)
  message(FATAL_ERROR "Could not find ORB-SLAM3 System.h under ${ORBSLAM3_ROOT_DIR}")
endif()

if(NOT ORBSLAM3_LIBRARY AND NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  find_library(ORBSLAM3_LIBRARY
    NAMES ORB_SLAM3 libORB_SLAM3 orbslam3 liborbslam3
    HINTS
      "${ORBSLAM3_ROOT_DIR}/lib"
      "${ORBSLAM3_ROOT_DIR}/build/lib"
      "${ORBSLAM3_ROOT_DIR}"
  )
endif()

if(NOT DBOW2_LIBRARY AND NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  find_library(DBOW2_LIBRARY
    NAMES DBoW2 libDBoW2
    HINTS
      "${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/lib"
      "${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/build/lib"
      "${ORBSLAM3_ROOT_DIR}/lib"
  )
endif()

if(NOT G2O_LIBRARY AND NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  find_library(G2O_LIBRARY
    NAMES g2o libg2o
    HINTS
      "${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/lib"
      "${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/build/lib"
      "${ORBSLAM3_ROOT_DIR}/lib"
  )
endif()

unset(OPENCV_INCLUDE_DIR CACHE)
if(OPENCV_IOS_DIR)
  find_path(OPENCV_INCLUDE_DIR
    NAMES opencv2/core.hpp
    HINTS
      "${OPENCV_IOS_DIR}/Headers"
      "${OPENCV_IOS_DIR}/opencv2.framework/Headers"
      "${OPENCV_IOS_DIR}/ios-arm64/opencv2.framework/Headers"
      "${OPENCV_IOS_DIR}/ios-arm64_x86_64-simulator/opencv2.framework/Headers"
      "${OPENCV_IOS_DIR}/ios-arm64-simulator/opencv2.framework/Headers"
      "${OPENCV_IOS_DIR}/build/include"
      "${OPENCV_IOS_DIR}/include"
      "${OPENCV_IOS_DIR}"
    NO_CMAKE_FIND_ROOT_PATH
  )
endif()

if(SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  if(NOT EIGEN3_INCLUDE_DIR)
    find_path(EIGEN3_INCLUDE_DIR
      NAMES Eigen/Core
    HINTS
        /opt/homebrew/opt/eigen/include/eigen3
        /usr/local/opt/eigen/include/eigen3
        /opt/homebrew/include/eigen3
        /usr/local/include/eigen3
      NO_CMAKE_FIND_ROOT_PATH
    )
  endif()

  if(NOT BOOST_INCLUDE_DIR)
    find_path(BOOST_INCLUDE_DIR
      NAMES boost/serialization/serialization.hpp
      HINTS
        /opt/homebrew/opt/boost/include
        /usr/local/opt/boost/include
        /opt/homebrew/include
        /usr/local/include
      NO_CMAKE_FIND_ROOT_PATH
    )
  endif()

  if(NOT EIGEN3_INCLUDE_DIR)
    message(FATAL_ERROR "Could not find Eigen headers. Set -DEIGEN3_INCLUDE_DIR=/path/to/eigen3")
  endif()

  if(NOT BOOST_INCLUDE_DIR)
    message(FATAL_ERROR "Could not find Boost headers. Set -DBOOST_INCLUDE_DIR=/path/to/boost/include")
  endif()
elseif(NOT ORBSLAM3_LIBRARY)
  message(FATAL_ERROR "Could not find libORB_SLAM3. Set -DORBSLAM3_LIBRARY=/path/to/libORB_SLAM3.a")
endif()

if(NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE AND NOT DBOW2_LIBRARY)
  message(FATAL_ERROR "Could not find libDBoW2. Set -DDBOW2_LIBRARY=/path/to/libDBoW2.a")
endif()

if(NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE AND NOT G2O_LIBRARY)
  message(FATAL_ERROR "Could not find libg2o. Set -DG2O_LIBRARY=/path/to/libg2o.a")
endif()

if(NOT OPENCV_INCLUDE_DIR)
  message(FATAL_ERROR "Could not find OpenCV iOS headers. Set -DOPENCV_IOS_DIR=/path/to/OpenCV.xcframework or OpenCV build")
endif()

set(SITEWALK_ORBSLAM3_IOS_SOURCES src/sitewalk_orbslam3_ios.cpp)

if(SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  list(APPEND SITEWALK_ORBSLAM3_IOS_SOURCES
    ${ORBSLAM3_ROOT_DIR}/src/System.cc
    ${ORBSLAM3_ROOT_DIR}/src/Tracking.cc
    ${ORBSLAM3_ROOT_DIR}/src/LocalMapping.cc
    ${ORBSLAM3_ROOT_DIR}/src/LoopClosing.cc
    ${ORBSLAM3_ROOT_DIR}/src/ORBextractor.cc
    ${ORBSLAM3_ROOT_DIR}/src/ORBmatcher.cc
    ${ORBSLAM3_ROOT_DIR}/src/FrameDrawer.cc
    ${ORBSLAM3_ROOT_DIR}/src/Converter.cc
    ${ORBSLAM3_ROOT_DIR}/src/MapPoint.cc
    ${ORBSLAM3_ROOT_DIR}/src/KeyFrame.cc
    ${ORBSLAM3_ROOT_DIR}/src/Atlas.cc
    ${ORBSLAM3_ROOT_DIR}/src/Map.cc
    ${ORBSLAM3_ROOT_DIR}/src/Optimizer.cc
    ${ORBSLAM3_ROOT_DIR}/src/Frame.cc
    ${ORBSLAM3_ROOT_DIR}/src/KeyFrameDatabase.cc
    ${ORBSLAM3_ROOT_DIR}/src/Sim3Solver.cc
    ${ORBSLAM3_ROOT_DIR}/src/ImuTypes.cc
    ${ORBSLAM3_ROOT_DIR}/src/G2oTypes.cc
    ${ORBSLAM3_ROOT_DIR}/src/CameraModels/Pinhole.cpp
    ${ORBSLAM3_ROOT_DIR}/src/CameraModels/KannalaBrandt8.cpp
    ${ORBSLAM3_ROOT_DIR}/src/OptimizableTypes.cpp
    ${ORBSLAM3_ROOT_DIR}/src/MLPnPsolver.cpp
    ${ORBSLAM3_ROOT_DIR}/src/GeometricTools.cc
    ${ORBSLAM3_ROOT_DIR}/src/TwoViewReconstruction.cc
    ${ORBSLAM3_ROOT_DIR}/src/Config.cc
    ${ORBSLAM3_ROOT_DIR}/src/Settings.cc
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/BowVector.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/FORB.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/FeatureVector.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2/ScoringObject.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils/Random.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils/Timestamp.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_sba.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_six_dof_expmap.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types/types_seven_dof_expmap.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/batch_stats.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/cache.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/estimate_propagator.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/factory.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_dijkstra.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_graph.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/hyper_graph_action.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/jacobian_workspace.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/marginal_covariance_cholesky.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/matrix_structure.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_factory.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_gauss_newton.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_levenberg.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimization_algorithm_with_hessian.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/optimizable_graph.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/parameter.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/parameter_container.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel_factory.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/robust_kernel_impl.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/solver.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core/sparse_optimizer.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/os_specific.c
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/property.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/string_tools.cpp
    ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff/timeutil.cpp
    headless/MapDrawer.cc
    headless/Viewer.cc
  )
endif()

add_library(sitewalk_orbslam3_ios STATIC ${SITEWALK_ORBSLAM3_IOS_SOURCES})

target_compile_definitions(sitewalk_orbslam3_ios
  PUBLIC SITEWALK_ORBSLAM3_AVAILABLE=1
  PRIVATE SITEWALK_ORBSLAM3_HAS_CORE=1
)
target_include_directories(sitewalk_orbslam3_ios PUBLIC
  include
  headless
  ${ORBSLAM3_ROOT_DIR}
  ${ORBSLAM3_INCLUDE_DIR}
  ${ORBSLAM3_ROOT_DIR}/include/CameraModels
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/Sophus
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DBoW2
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/DBoW2/DUtils
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/core
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/types
  ${ORBSLAM3_ROOT_DIR}/Thirdparty/g2o/g2o/stuff
  ${OPENCV_INCLUDE_DIR}
  ${EIGEN3_INCLUDE_DIR}
  ${BOOST_INCLUDE_DIR}
)

target_compile_definitions(sitewalk_orbslam3_ios PRIVATE
  COMPILEDWITHC14=1
  EIGEN_MPL2_ONLY=1
  IOS=1
  SITEWALK_IOS_HEADLESS=1
)

if(NOT SITEWALK_BUILD_ORBSLAM3_FROM_SOURCE)
  target_link_libraries(sitewalk_orbslam3_ios PUBLIC
    ${ORBSLAM3_LIBRARY}
    ${DBOW2_LIBRARY}
    ${G2O_LIBRARY}
  )
endif()

message(STATUS "[sitewalk] ORB-SLAM3 include: ${ORBSLAM3_INCLUDE_DIR}")
message(STATUS "[sitewalk] ORB-SLAM3 library: ${ORBSLAM3_LIBRARY}")
message(STATUS "[sitewalk] DBoW2 library: ${DBOW2_LIBRARY}")
message(STATUS "[sitewalk] g2o library: ${G2O_LIBRARY}")
message(STATUS "[sitewalk] OpenCV include: ${OPENCV_INCLUDE_DIR}")
