#include <jni.h>
#include <android/log.h>

#include "sitewalk_orbslam3_android.hpp"

#define LOG_TAG "SitewalkORB"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using sitewalk_orbslam3_android::MonocularSession;
using sitewalk_orbslam3_android::PoseSample;
using sitewalk_orbslam3_android::RunOptions;

namespace {

MonocularSession* sessionFromHandle(jlong handle) {
  return reinterpret_cast<MonocularSession*>(handle);
}

std::string jstringToStd(JNIEnv* env, jstring value) {
  if (value == nullptr) {
    return {};
  }
  const char* chars = env->GetStringUTFChars(value, nullptr);
  std::string result(chars != nullptr ? chars : "");
  if (chars != nullptr) {
    env->ReleaseStringUTFChars(value, chars);
  }
  return result;
}

}  // namespace

extern "C" {

JNIEXPORT jboolean JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeIsAvailable(JNIEnv*, jobject)
{
    return sitewalk_orbslam3_android::backend_available() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeBackendStatus(JNIEnv* env, jobject)
{
    return env->NewStringUTF(sitewalk_orbslam3_android::backend_status().c_str());
}

JNIEXPORT jlong JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeCreateSession(
    JNIEnv* env, jobject, jstring vocabularyPath, jstring settingsPath)
{
    RunOptions options;
    options.vocabularyPath = jstringToStd(env, vocabularyPath);
    options.settingsPath = jstringToStd(env, settingsPath);

    auto* session = new MonocularSession(options);
    if (!session->is_open()) {
        LOGE("Failed to open ORB-SLAM3 session: %s", session->error_message().c_str());
        delete session;
        return 0;
    }
    LOGI("ORB-SLAM3 session opened");
    return reinterpret_cast<jlong>(session);
}

JNIEXPORT jdoubleArray JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeTrackFrame(
    JNIEnv* env, jobject, jlong handle, jbyteArray gray, jint width, jint height,
    jint stride, jdouble timestampSeconds)
{
    MonocularSession* session = sessionFromHandle(handle);
    if (session == nullptr) {
        return nullptr;
    }

    jbyte* bytes = env->GetByteArrayElements(gray, nullptr);
    if (bytes == nullptr) {
        return nullptr;
    }

    PoseSample pose;
    const bool tracked = session->track_monochrome_frame(
        reinterpret_cast<const unsigned char*>(bytes), width, height, stride,
        timestampSeconds, &pose);

    env->ReleaseByteArrayElements(gray, bytes, JNI_ABORT);

    if (!tracked) {
        return nullptr;
    }

    jdoubleArray result = env->NewDoubleArray(8);
    if (result == nullptr) {
        return nullptr;
    }
    const jdouble values[8] = {
        pose.tx, pose.ty, pose.tz, pose.qx, pose.qy, pose.qz, pose.qw,
        static_cast<jdouble>(pose.mapId),
    };
    env->SetDoubleArrayRegion(result, 0, 8, values);
    return result;
}

JNIEXPORT void JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeReset(JNIEnv*, jobject, jlong handle)
{
    MonocularSession* session = sessionFromHandle(handle);
    if (session != nullptr) {
        session->reset();
    }
}

JNIEXPORT void JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeDestroySession(JNIEnv*, jobject, jlong handle)
{
    MonocularSession* session = sessionFromHandle(handle);
    if (session != nullptr) {
        session->shutdown();
        delete session;
        LOGI("ORB-SLAM3 session destroyed");
    }
}

} // extern "C"
