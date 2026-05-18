#!/usr/bin/env bash
set -euo pipefail

ROOT="${1:-/private/tmp/sitewalk-orbslam3/ORB_SLAM3}"
PARENT="$(dirname "$ROOT")"
ANDROID_CMAKE_BIN="/Users/hadikhan/Library/Android/sdk/cmake/3.22.1/bin"
PANGOLIN_ROOT="${PANGOLIN_ROOT:-$PARENT/Pangolin}"
PANGOLIN_PREFIX="${PANGOLIN_PREFIX:-$PARENT/pangolin-install}"

if ! command -v cmake >/dev/null 2>&1 && [[ -x "$ANDROID_CMAKE_BIN/cmake" ]]; then
  export PATH="$ANDROID_CMAKE_BIN:$PATH"
fi

if ! command -v cmake >/dev/null 2>&1; then
  echo "cmake is required. Install it with Homebrew or Android Studio's CMake package." >&2
  exit 1
fi

OPENCV_DIR="${OPENCV_DIR:-}"
if [[ -z "$OPENCV_DIR" ]]; then
  for candidate in \
    /opt/homebrew/opt/opencv/lib/cmake/opencv4 \
    /usr/local/opt/opencv/lib/cmake/opencv4; do
    if [[ -f "$candidate/OpenCVConfig.cmake" ]]; then
      OPENCV_DIR="$candidate"
      break
    fi
  done
fi

CMAKE_EXTRA_ARGS=("-DCMAKE_POLICY_VERSION_MINIMUM=3.5")
if [[ -n "$OPENCV_DIR" ]]; then
  CMAKE_EXTRA_ARGS+=("-DOpenCV_DIR=$OPENCV_DIR")
fi

EIGEN3_DIR="${EIGEN3_DIR:-}"
if [[ -z "$EIGEN3_DIR" ]]; then
  for candidate in \
    /opt/homebrew/Cellar/eigen/3.4.0_1/share/eigen3/cmake \
    /opt/homebrew/opt/eigen/share/eigen3/cmake \
    /usr/local/opt/eigen/share/eigen3/cmake; do
    if [[ -f "$candidate/Eigen3Config.cmake" ]]; then
      EIGEN3_DIR="$candidate"
      break
    fi
  done
fi
if [[ -n "$EIGEN3_DIR" ]]; then
  CMAKE_EXTRA_ARGS+=("-DEigen3_DIR=$EIGEN3_DIR")
fi

BOOST_INCLUDE_DIR="${BOOST_INCLUDE_DIR:-}"
BOOST_LIBRARY_DIR="${BOOST_LIBRARY_DIR:-}"
OPENSSL_LIBRARY_DIR="${OPENSSL_LIBRARY_DIR:-}"
if [[ -z "$BOOST_INCLUDE_DIR" ]]; then
  for candidate in \
    /opt/homebrew/opt/boost/include \
    /usr/local/opt/boost/include; do
    if [[ -f "$candidate/boost/serialization/serialization.hpp" ]]; then
      BOOST_INCLUDE_DIR="$candidate"
      break
    fi
  done
fi
if [[ -n "$BOOST_INCLUDE_DIR" ]]; then
  export CPATH="$BOOST_INCLUDE_DIR:${CPATH:-}"
fi
if [[ -z "$BOOST_LIBRARY_DIR" ]]; then
  for candidate in \
    /opt/homebrew/opt/boost/lib \
    /usr/local/opt/boost/lib; do
    if [[ -f "$candidate/libboost_serialization.dylib" || -f "$candidate/libboost_serialization.so" ]]; then
      BOOST_LIBRARY_DIR="$candidate"
      break
    fi
  done
fi
if [[ -z "$OPENSSL_LIBRARY_DIR" ]]; then
  for candidate in \
    /opt/homebrew/opt/openssl@3/lib \
    /usr/local/opt/openssl@3/lib; do
    if [[ -f "$candidate/libcrypto.dylib" || -f "$candidate/libcrypto.so" ]]; then
      OPENSSL_LIBRARY_DIR="$candidate"
      break
    fi
  done
fi
HOMEBREW_INCLUDE_DIR=""
for candidate in /opt/homebrew/include /usr/local/include; do
  if [[ -f "$candidate/GL/glew.h" ]]; then
    HOMEBREW_INCLUDE_DIR="$candidate"
    export CPATH="$HOMEBREW_INCLUDE_DIR:${CPATH:-}"
    break
  fi
done

mkdir -p "$PARENT"

PANGOLIN_DIR="${PANGOLIN_DIR:-}"
if [[ -z "$PANGOLIN_DIR" ]]; then
  for candidate in \
    "$PANGOLIN_PREFIX/lib/cmake/Pangolin" \
    /opt/homebrew/opt/pangolin/lib/cmake/Pangolin \
    /usr/local/opt/pangolin/lib/cmake/Pangolin; do
    if [[ -f "$candidate/PangolinConfig.cmake" ]]; then
      PANGOLIN_DIR="$candidate"
      break
    fi
  done
fi

if [[ -z "$PANGOLIN_DIR" ]]; then
  if [[ ! -d "$PANGOLIN_ROOT/.git" ]]; then
    git clone --depth 1 https://github.com/stevenlovegrove/Pangolin.git "$PANGOLIN_ROOT"
  fi
  cmake -S "$PANGOLIN_ROOT" -B "$PANGOLIN_ROOT/build" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$PANGOLIN_PREFIX" \
    -DBUILD_EXAMPLES=OFF \
    -DBUILD_TESTS=OFF
  cmake --build "$PANGOLIN_ROOT/build" --target install -- -j4
  PANGOLIN_DIR="$PANGOLIN_PREFIX/lib/cmake/Pangolin"
fi

if [[ -n "$PANGOLIN_DIR" ]]; then
  CMAKE_EXTRA_ARGS+=("-DPangolin_DIR=$PANGOLIN_DIR")
fi

if [[ ! -d "$ROOT/.git" ]]; then
  git clone https://github.com/UZ-SLAMLab/ORB_SLAM3.git "$ROOT"
fi

cd "$ROOT"

if [[ ! -f Vocabulary/ORBvoc.txt && -f Vocabulary/ORBvoc.txt.tar.gz ]]; then
  tar -xf Vocabulary/ORBvoc.txt.tar.gz -C Vocabulary
fi

# ORB-SLAM3's bundled g2o still uses std::tr1 headers, which current macOS
# AppleClang no longer ships. This keeps the temporary desktop proof build
# compatible without changing ORB-SLAM3's behavior.
perl -pi -e \
  's/#include <tr1\/memory>/#include <memory>/g; s/#include <tr1\/unordered_map>/#include <unordered_map>/g; s/std::tr1::shared_ptr/std::shared_ptr/g; s/std::tr1::unordered_map/std::unordered_map/g' \
  Thirdparty/g2o/g2o/core/*.h
perl -pi -e 's/#include\s*<stdint-gcc.h>/#include <stdint.h>/g' \
  Thirdparty/DBoW2/DBoW2/FORB.cpp \
  src/*.cc \
  include/*.h
perl -pi -e 's/std::chrono::monotonic_clock/std::chrono::steady_clock/g' \
  Examples/Monocular/*.cc \
  Examples/RGB-D/*.cc \
  Examples/Stereo/*.cc
perl -pi -e 's/ORB_SLAM3::System SLAM\(argv\[1\],argv\[2\],ORB_SLAM3::System::MONOCULAR,true\)/ORB_SLAM3::System SLAM(argv[1],argv[2],ORB_SLAM3::System::MONOCULAR,false)/g' \
  Examples/Monocular/mono_tum.cc
perl -pi -e 's/-std=c\+\+11/-std=c++14/g; s/COMPILEDWITHC11/COMPILEDWITHC14/g; s/Using flag -std=c\+\+11/Using flag -std=c++14/g' CMakeLists.txt
if [[ "$(uname -s)" == "Darwin" ]]; then
  perl -pi -e 's/libDBoW2\.so/libDBoW2.dylib/g; s/libg2o\.so/libg2o.dylib/g' CMakeLists.txt
fi
if [[ -n "$BOOST_INCLUDE_DIR" ]]; then
  BOOST_INCLUDE_ESC="${BOOST_INCLUDE_DIR//\//\\/}"
  perl -0pi -e "s/\\n\\\${Pangolin_INCLUDE_DIRS}\\n\\)/\\n\\\${Pangolin_INCLUDE_DIRS}\\n$BOOST_INCLUDE_ESC\\n\\)/s" CMakeLists.txt
fi
if [[ -n "$BOOST_LIBRARY_DIR" ]]; then
  BOOST_LIBRARY_DIR="$BOOST_LIBRARY_DIR" perl -0pi -e 's/(set\(CMAKE_LIBRARY_OUTPUT_DIRECTORY \$\{PROJECT_SOURCE_DIR\}\/lib\)\n)(?!link_directories)/$1 . "link_directories($ENV{BOOST_LIBRARY_DIR})\n"/se' CMakeLists.txt
fi
if [[ -n "$OPENSSL_LIBRARY_DIR" ]]; then
  OPENSSL_LIBRARY_DIR="$OPENSSL_LIBRARY_DIR" perl -0pi -e 's/(set\(CMAKE_LIBRARY_OUTPUT_DIRECTORY \$\{PROJECT_SOURCE_DIR\}\/lib\)\n(?:link_directories\([^\n]+\)\n)?)(?!link_directories\(\Q$ENV{OPENSSL_LIBRARY_DIR}\E\))/$1 . "link_directories($ENV{OPENSSL_LIBRARY_DIR})\n"/se' CMakeLists.txt
fi
if [[ -n "$HOMEBREW_INCLUDE_DIR" ]]; then
  HOMEBREW_INCLUDE_ESC="${HOMEBREW_INCLUDE_DIR//\//\\/}"
  perl -0pi -e "s/\\n\\\${Pangolin_INCLUDE_DIRS}\\n/\\n\\\${Pangolin_INCLUDE_DIRS}\\n$HOMEBREW_INCLUDE_ESC\\n/s" CMakeLists.txt
fi
perl -0pi -e 's/(target_link_libraries\(mono_tum \$\{PROJECT_NAME\}\)\n)(?!\n# Sitewalk desktop proof)/$1\n# Sitewalk desktop proof only needs mono_tum; skip the rest of ORB-SLAM3 examples.\nreturn()\n/s' CMakeLists.txt

perl -pi -e 's/ -DCMAKE_POLICY_VERSION_MINIMUM=3\.5//g; s/ -DOpenCV_DIR=\S+//g' build.sh
perl -pi -e 's/ -DEigen3_DIR=\S+//g; s/ -DPangolin_DIR=\S+//g' build.sh
perl -pi -e 's/^mkdir build$/mkdir -p build/g' build.sh
perl -pi -e "s/cmake \.\. -DCMAKE_BUILD_TYPE=Release/cmake .. -DCMAKE_BUILD_TYPE=Release ${CMAKE_EXTRA_ARGS[*]//\//\\/}/g" build.sh
perl -0pi -e 's/(echo "Configuring and building ORB_SLAM3 \.\.\."\n\nmkdir -p build\ncd build\ncmake \.\. -DCMAKE_BUILD_TYPE=Release[^\n]*\n)make -j\d*/$1cmake --build . --target mono_tum -- -j4/s' build.sh

chmod +x build.sh
./build.sh

cat <<EOF

ORB-SLAM3 desktop build finished.

Use it with:
python3 tools/orbslam3_offline/run_orbslam3_offline.py \\
  --video /path/to/video.mp4 \\
  --orbslam-root "$ROOT" \\
  --settings tools/orbslam3_offline/insta360_perspective_monocular.yaml \\
  --fps 10 \\
  --work-dir /tmp/sitewalk-orbslam3-run \\
  --output /tmp/sitewalk-orbslam3-trajectory.json
EOF
