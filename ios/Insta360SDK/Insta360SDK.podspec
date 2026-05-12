Pod::Spec.new do |s|
  s.name = 'Insta360SDK'
  s.version = '1.0.0'
  s.summary = 'Local wrapper for the Insta360 iOS SDK xcframeworks.'
  s.description = 'Links the manually supplied Insta360 iOS SDK frameworks into the Flutter iOS target.'
  s.homepage = 'https://github.com/Insta360Develop/iOS-SDK'
  s.license = { :type => 'Commercial', :text => 'See the Insta360 SDK license supplied with the SDK package.' }
  s.author = { 'Insta360' => 'https://www.insta360.com/developer/home' }
  s.platform = :ios, '13.0'
  s.source = { :path => '.' }
  s.vendored_frameworks = 'Frameworks/*.xcframework'
  s.frameworks = 'UIKit', 'Foundation', 'CoreBluetooth', 'CoreLocation', 'Network'
end
