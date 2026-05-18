#include <jni.h>
#include <android/log.h>

#define LOG_TAG "SitewalkORB"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

extern "C" {

JNIEXPORT jboolean JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeIsAvailable(JNIEnv*, jobject)
{
#ifdef ORB_SLAM3_AVAILABLE
    return JNI_TRUE;
#else
    return JNI_FALSE;
#endif
}

JNIEXPORT jstring JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeBackendStatus(JNIEnv* env, jobject)
{
#ifdef ORB_SLAM3_AVAILABLE
    return env->NewStringUTF(
        "ORB-SLAM3 native library was found at build time. The JNI tracking "
        "adapter still needs to be wired to ORB_SLAM3::System before analysis "
        "can produce poses."
    );
#else
    return env->NewStringUTF(
        "ORB-SLAM3 native library is not packaged in this APK. Build ORB-SLAM3 "
        "for Android arm64-v8a and rebuild with "
        "-Porbslam3_root=/path/to/orb-slam3-android-build."
    );
#endif
}

JNIEXPORT void JNICALL
Java_com_example_sitewalk_Orbslam3Engine_nativeDestroy(JNIEnv*, jobject)
{
    LOGI("ORB-SLAM3 native stub destroyed");
}

} // extern "C"
