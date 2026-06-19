#pragma once

#include <memory>
#include <string>

namespace sitewalk_orbslam3_android {

struct PoseSample {
  double timestampSeconds = 0.0;
  double tx = 0.0;
  double ty = 0.0;
  double tz = 0.0;
  double qx = 0.0;
  double qy = 0.0;
  double qz = 0.0;
  double qw = 1.0;
  // ORB-SLAM3 Atlas map id this pose belongs to. Changes when ORB-SLAM3
  // creates a new (coordinate-incompatible) map after sustained tracking
  // loss. Ground truth for segmenting the trajectory — do not infer map
  // resets from pose position, which cannot distinguish a real reset from a
  // legitimate relocalization back near a previous position (loop closure).
  long unsigned int mapId = 0;
};

struct RunOptions {
  std::string vocabularyPath;
  std::string settingsPath;
  double fps = 10.0;
};

bool backend_available();
std::string backend_status();

class MonocularSession {
 public:
  explicit MonocularSession(const RunOptions& options);
  ~MonocularSession();

  MonocularSession(const MonocularSession&) = delete;
  MonocularSession& operator=(const MonocularSession&) = delete;

  bool is_open() const;
  const std::string& error_message() const;

  bool track_monochrome_frame(
      const unsigned char* pixels,
      int width,
      int height,
      int bytesPerRow,
      double timestampSeconds,
      PoseSample* pose);

  // Clears the map and tracking state so the session can process a new walk
  // without reloading the vocabulary. Only valid on an open session.
  void reset();

  void shutdown();

 private:
  class Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace sitewalk_orbslam3_android
