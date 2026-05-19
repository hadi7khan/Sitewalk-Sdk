#include "sitewalk_orbslam3_ios.hpp"

#include <exception>

#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
#include <System.h>
#include <opencv2/core.hpp>
#include <sophus/se3.hpp>
#endif

namespace sitewalk_orbslam3_ios {

bool backend_available() {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
  return true;
#else
  return false;
#endif
}

std::string backend_status() {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
  return "ORB-SLAM3 iOS backend is linked";
#else
  return "ORB-SLAM3 iOS backend was built without ORB_SLAM3/OpenCV. "
         "Provide ORBSLAM3_ROOT_DIR, ORBSLAM3_LIBRARY, DBoW2/g2o libraries, "
         "and OpenCV iOS artifacts when building ios/Orbslam3.";
#endif
}

class MonocularSession::Impl {
 public:
  explicit Impl(const RunOptions& options) {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
    try {
      slam_ = std::make_unique<ORB_SLAM3::System>(
          options.vocabularyPath,
          options.settingsPath,
          ORB_SLAM3::System::MONOCULAR,
          false);
      open_ = true;
    } catch (const std::exception& error) {
      errorMessage_ = error.what();
    } catch (...) {
      errorMessage_ = "Unknown error while creating ORB_SLAM3::System";
    }
#else
    (void)options;
    errorMessage_ = backend_status();
#endif
  }

  ~Impl() {
    shutdown();
  }

  bool is_open() const {
    return open_;
  }

  const std::string& error_message() const {
    return errorMessage_;
  }

  bool track_monochrome_frame(
      const unsigned char* pixels,
      int width,
      int height,
      int bytesPerRow,
      double timestampSeconds,
      PoseSample* pose) {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
    if (!open_ || slam_ == nullptr) {
      errorMessage_ = "ORB-SLAM3 session is not open";
      return false;
    }
    if (pixels == nullptr || width <= 0 || height <= 0 || bytesPerRow < width) {
      errorMessage_ = "Invalid grayscale frame passed to ORB-SLAM3";
      return false;
    }

    try {
      cv::Mat image(height, width, CV_8UC1, const_cast<unsigned char*>(pixels), bytesPerRow);
      Sophus::SE3f cameraFromWorld = slam_->TrackMonocular(image, timestampSeconds);

      // Only record pose when tracking is actually OK (state 2).
      // States 0/1/3/4 mean not-yet-initialized, recently-lost, or lost —
      // TrackMonocular still returns (identity or stale) SE3 in those cases.
      const int state = slam_->GetTrackingState();
      if (state != 2) {
        return false;
      }

      Sophus::SE3f worldFromCamera = cameraFromWorld.inverse();
      Eigen::Vector3f translation = worldFromCamera.translation();
      Eigen::Quaternionf rotation = worldFromCamera.so3().unit_quaternion();

      if (pose != nullptr) {
        pose->timestampSeconds = timestampSeconds;
        pose->tx = static_cast<double>(translation.x());
        pose->ty = static_cast<double>(translation.y());
        pose->tz = static_cast<double>(translation.z());
        pose->qx = static_cast<double>(rotation.x());
        pose->qy = static_cast<double>(rotation.y());
        pose->qz = static_cast<double>(rotation.z());
        pose->qw = static_cast<double>(rotation.w());
      }
      return true;
    } catch (const std::exception& error) {
      errorMessage_ = error.what();
      return false;
    } catch (...) {
      errorMessage_ = "Unknown error while tracking ORB-SLAM3 frame";
      return false;
    }
#else
    (void)pixels;
    (void)width;
    (void)height;
    (void)bytesPerRow;
    (void)timestampSeconds;
    (void)pose;
    errorMessage_ = backend_status();
    return false;
#endif
  }

  void reset() {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
    if (slam_ != nullptr && open_) {
      try {
        slam_->Reset();
        errorMessage_.clear();
      } catch (const std::exception& error) {
        errorMessage_ = error.what();
        open_ = false;
      } catch (...) {
        errorMessage_ = "Unknown error while resetting ORB-SLAM3 session";
        open_ = false;
      }
    }
#endif
  }

  void shutdown() {
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
    if (slam_ != nullptr) {
      try {
        slam_->Shutdown();
      } catch (...) {
      }
      slam_.reset();
    }
#endif
    open_ = false;
  }

 private:
  bool open_ = false;
  std::string errorMessage_;
#if defined(SITEWALK_ORBSLAM3_HAS_CORE)
  std::unique_ptr<ORB_SLAM3::System> slam_;
#endif
};

MonocularSession::MonocularSession(const RunOptions& options)
    : impl_(std::make_unique<Impl>(options)) {}

MonocularSession::~MonocularSession() = default;

bool MonocularSession::is_open() const {
  return impl_ != nullptr && impl_->is_open();
}

const std::string& MonocularSession::error_message() const {
  static const std::string empty;
  return impl_ == nullptr ? empty : impl_->error_message();
}

bool MonocularSession::track_monochrome_frame(
    const unsigned char* pixels,
    int width,
    int height,
    int bytesPerRow,
    double timestampSeconds,
    PoseSample* pose) {
  return impl_ != nullptr &&
         impl_->track_monochrome_frame(pixels, width, height, bytesPerRow, timestampSeconds, pose);
}

void MonocularSession::reset() {
  if (impl_ != nullptr) {
    impl_->reset();
  }
}

void MonocularSession::shutdown() {
  if (impl_ != nullptr) {
    impl_->shutdown();
  }
}

}  // namespace sitewalk_orbslam3_ios
