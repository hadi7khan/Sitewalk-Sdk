#include "MapDrawer.h"

namespace ORB_SLAM3 {

MapDrawer::MapDrawer(Atlas* pAtlas, const string&, Settings*) : mpAtlas(pAtlas) {}

void MapDrawer::newParameterLoader(Settings*) {}

void MapDrawer::DrawMapPoints() {}

void MapDrawer::DrawKeyFrames(const bool, const bool, const bool, const bool) {}

void MapDrawer::DrawCurrentCamera(pangolin::OpenGlMatrix&) {}

void MapDrawer::SetCurrentCameraPose(const Sophus::SE3f& Tcw) {
  std::unique_lock<std::mutex> lock(mMutexCamera);
  mCameraPose = Tcw;
}

void MapDrawer::SetReferenceKeyFrame(KeyFrame*) {}

void MapDrawer::GetCurrentOpenGLCameraMatrix(pangolin::OpenGlMatrix& M, pangolin::OpenGlMatrix& MOw) {
  M.SetIdentity();
  MOw.SetIdentity();
}

bool MapDrawer::ParseViewerParamFile(cv::FileStorage&) {
  return true;
}

}  // namespace ORB_SLAM3
