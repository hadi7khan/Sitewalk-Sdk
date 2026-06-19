import java.util.Properties

plugins {
    id("com.android.application")
    id("kotlin-android")
    // The Flutter Gradle Plugin must be applied after the Android and Kotlin Gradle plugins.
    id("dev.flutter.flutter-gradle-plugin")
}

// Local-machine ORB-SLAM3 checkout path, e.g. `orbslam3.root=/path/to/ORB_SLAM3`
// in android/local.properties — lets `flutter run` (no -P flags) build the real
// ORB-SLAM3 backend instead of the availability stub.
val localProperties = Properties().apply {
    val localPropertiesFile = rootProject.file("local.properties")
    if (localPropertiesFile.exists()) {
        localPropertiesFile.inputStream().use { load(it) }
    }
}

android {
    namespace = "com.example.sitewalk"
    compileSdk = 36
    ndkVersion = flutter.ndkVersion

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }

    kotlinOptions {
        jvmTarget = JavaVersion.VERSION_11.toString()
    }

    // ── ORB-SLAM3 native build ───────────────────────────────────────────────
    // Compiles orbslam3_jni.cpp → libsitewalk_orbslam3.so via the NDK.
    // Pass -Porbslam3_root=/path/to/orb-slam3-android-build when available.
    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }

    defaultConfig {
        applicationId = "com.example.sitewalk"
        minSdk = 28
        targetSdk = 34
        versionCode = flutter.versionCode
        versionName = flutter.versionName
        ndk {
            abiFilters += listOf("arm64-v8a")
        }
        externalNativeBuild {
            cmake {
                cppFlags += "-std=c++17"
                abiFilters += listOf("arm64-v8a")
                val orbslam3Root = project.findProperty("orbslam3_root")?.toString()
                    ?: localProperties.getProperty("orbslam3.root")
                if (!orbslam3Root.isNullOrBlank()) {
                    arguments += "-DORB_SLAM3_ROOT_DIR=$orbslam3Root"
                }
            }
        }
    }

    buildTypes {
        release {
            // TODO: Add your own signing config for the release build.
            // Signing with the debug keys for now, so `flutter run --release` works.
            signingConfig = signingConfigs.getByName("debug")
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }

    packaging {
        jniLibs {
            excludes += setOf(
                "lib/armeabi-v7a/**",
                "lib/x86/**",
                "lib/x86_64/**"
            )
            // Insta360 SDK and OpenCV both bundle libc++_shared.so — pick one.
            pickFirsts += setOf("lib/arm64-v8a/libc++_shared.so")
        }
    }
}

flutter {
    source = "../.."
}

dependencies {
    implementation("com.arashivision.sdk:sdkcamera:1.10.1")
    implementation("com.arashivision.sdk:sdkmedia:1.10.1")
    implementation("com.google.ar:core:1.45.0")
    implementation("org.opencv:opencv:4.9.0")
}
