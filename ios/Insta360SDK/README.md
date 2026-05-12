# Insta360 iOS SDK

Download the Insta360 iOS SDK from the official developer program, then place the supplied frameworks here:

```text
ios/Insta360SDK/Frameworks/INSCoreMedia.xcframework
ios/Insta360SDK/Frameworks/INSCameraServiceSDK.xcframework
ios/Insta360SDK/Frameworks/INSCameraSDK.xcframework
ios/Insta360SDK/Frameworks/SSZipArchive.xcframework
```

After copying the frameworks, run:

```sh
cd ios
pod install
```

The Flutter channel is already wired in `Runner/AppDelegate.swift`. Until the frameworks are present, iOS builds still compile and camera calls return `INSTA360_SDK_MISSING`.
