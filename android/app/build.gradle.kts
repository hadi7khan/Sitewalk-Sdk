plugins {
    id("com.android.application")
    id("kotlin-android")
    // The Flutter Gradle Plugin must be applied after the Android and Kotlin Gradle plugins.
    id("dev.flutter.flutter-gradle-plugin")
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
                val orbslam3Root = project.findProperty("orbslam3_root")?.toString()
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
    implementation("com.arashivision.sdk:sdkcamera:1.8.2_build_04")
    implementation("com.arashivision.sdk:sdkmedia:1.8.2_build_04")
    implementation("com.google.ar:core:1.45.0")
    implementation("org.opencv:opencv:4.9.0")
}

configurations.configureEach {
    resolutionStrategy.eachDependency {
        if (requested.group == "com.arashivision.sdk" && requested.name == "sdkmedia") {
            useVersion("1.8.2_build_04")
            because("Insta360 SDK 1.8.2_build_04 should not resolve the older sdkmedia:1.8.2 artifact.")
        }
    }
}
