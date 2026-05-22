import 'dart:async';

import 'package:flutter/foundation.dart';
import 'package:flutter/material.dart';
import 'package:flutter/services.dart';
import 'package:sitewalk/src/features/trajectory_path_preview.dart';

class CameraControlScreen extends StatefulWidget {
  const CameraControlScreen({super.key});

  @override
  State<CameraControlScreen> createState() => _CameraControlScreenState();
}

class _CameraControlScreenState extends State<CameraControlScreen> {
  static const platform = MethodChannel('com.example.sitewalk/camera');

  bool _isConnected = false;
  bool _isConnecting = false;
  bool _isRecording = false;
  bool _isStartingRecording = false;
  bool _hasLastVideo = false;
  bool _isPreparingPreview = false;
  bool _isTrajectoryActive = false;
  bool _hasLastTrajectory = false;
  String _connectionStatus = 'Disconnected';
  String _batteryLevel = 'Unknown';
  String _storageInfo = 'Unknown';
  String _currentMode = 'Photo';
  String _trajectoryStatus = 'Idle';
  String? _activeCaptureId;
  Map<String, dynamic>? _lastTrajectory;
  Timer? _connectionTimeout;

  Future<T?> _invokeCameraMethod<T>(
    String method, [
    dynamic arguments,
    Duration timeout = const Duration(seconds: 30),
  ]) {
    return platform.invokeMethod<T>(method, arguments).timeout(timeout);
  }

  @override
  void initState() {
    super.initState();
    _setupMethodCallHandler();
  }

  void _setupMethodCallHandler() {
    platform.setMethodCallHandler((call) async {
      switch (call.method) {
        case 'onCameraConnected':
          _connectionTimeout?.cancel();
          setState(() {
            _isConnected = true;
            _isConnecting = false;
            _connectionStatus = 'Connected';
          });
          _showSnackBar('Camera connected successfully');
          break;
        case 'onCameraDisconnected':
          _connectionTimeout?.cancel();
          setState(() {
            _isConnected = false;
            _isConnecting = false;
            _connectionStatus = 'Disconnected';
            _isRecording = false;
          });
          _showSnackBar('Camera disconnected');
          break;
        case 'onCameraConnectionError':
          _connectionTimeout?.cancel();
          setState(() {
            _isConnected = false;
            _isConnecting = false;
            _connectionStatus = 'Connection failed';
          });
          _showSnackBar('Camera connection failed: ${call.arguments}');
          break;
        case 'onCameraConnectionStatus':
          setState(() {
            _connectionStatus = call.arguments?.toString() ?? 'Connecting...';
          });
          break;
        case 'onBatteryUpdate':
          setState(() {
            _batteryLevel = '${call.arguments}%';
          });
          break;
        case 'onStorageUpdate':
          setState(() {
            _storageInfo = call.arguments;
          });
          break;
        case 'onRecordingStarted':
          setState(() {
            _isRecording = true;
            _isStartingRecording = false;
          });
          _showSnackBar('Recording started');
          break;
        case 'onRecordingStopped':
          setState(() {
            _isRecording = false;
            _isStartingRecording = false;
            _hasLastVideo = true;
          });
          _showSnackBar('Recording stopped');
          break;
        case 'onLastVideoReady':
          setState(() {
            _hasLastVideo = true;
          });
          break;
        case 'onRecordingError':
          setState(() {
            _isRecording = false;
            _isStartingRecording = false;
          });
          _showSnackBar('Recording failed: ${call.arguments}');
          break;
        case 'onTrajectoryStarted':
          setState(() {
            _isTrajectoryActive = true;
            final arguments = call.arguments;
            if (arguments is Map && arguments['status'] != null) {
              _trajectoryStatus = arguments['status'].toString();
            } else if (arguments is Map && arguments['source'] != null) {
              _trajectoryStatus = 'Tracking with ${arguments['source']}';
            } else {
              _trajectoryStatus = 'Tracking';
            }
          });
          break;
        case 'onTrajectoryPoint':
          setState(() {
            final arguments = call.arguments;
            if (arguments is Map && arguments['status'] != null) {
              _trajectoryStatus = arguments['status'].toString();
            } else {
              _trajectoryStatus = 'Tracking path...';
            }
          });
          break;
        case 'onTrajectoryStopped':
          if (call.arguments is Map) {
            _setLastTrajectory(call.arguments);
          } else {
            await _loadLastTrajectory(showPreview: false);
          }
          break;
        case 'onTrajectoryError':
          setState(() {
            _isTrajectoryActive = false;
            _trajectoryStatus = 'Unavailable';
          });
          _showSnackBar('Trajectory error: ${call.arguments}');
          break;
        case 'onRecordingTimeChanged':
          if (!_isRecording) {
            setState(() {
              _isRecording = true;
              _isStartingRecording = false;
            });
          }
          break;
        case 'onPreviewStatus':
          final status = call.arguments?.toString() ?? 'Preparing preview...';
          setState(() {
            _isPreparingPreview = status == 'Downloading preview...';
            if (status.startsWith('Downloading video')) {
              _trajectoryStatus = status;
            }
          });
          if (!status.startsWith('Downloading video')) {
            _showSnackBar(status);
          }
          break;
        case 'onPreviewError':
          setState(() {
            _isPreparingPreview = false;
          });
          _showSnackBar('Preview failed: ${call.arguments}');
          break;
      }
    });
  }

  Future<void> _connectCamera() async {
    _connectionTimeout?.cancel();
    setState(() {
      _isConnecting = true;
      _connectionStatus = 'Connecting...';
    });

    try {
      final result = await platform.invokeMethod('connectCamera');
      if (result == true) {
        _startConnectionTimeout();
      }
    } on PlatformException catch (e) {
      _connectionTimeout?.cancel();
      setState(() {
        _isConnecting = false;
        _connectionStatus = 'Disconnected';
      });
      _showSnackBar('Failed to connect: ${e.message}');
    }
  }

  Future<void> _disconnectCamera() async {
    try {
      _connectionTimeout?.cancel();
      await platform.invokeMethod('disconnectCamera');
    } on PlatformException catch (e) {
      _showSnackBar('Failed to disconnect: ${e.message}');
    }
  }

  Future<void> _takePicture() async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    try {
      final result = await platform.invokeMethod('takePicture');
      if (result == true) {
        _showSnackBar('Picture captured!');
      }
    } on PlatformException catch (e) {
      _showSnackBar('Failed to take picture: ${e.message}');
    }
  }

  Future<void> _startRecording() async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    setState(() {
      _isStartingRecording = true;
      _currentMode = 'Video';
      _trajectoryStatus = 'Starting...';
    });

    try {
      await _startTrajectorySession();
      final result = await platform.invokeMethod('startRecording');
      if (result == true) {
        _showSnackBar('Starting recording...');
      }
    } on PlatformException catch (e) {
      setState(() {
        _isStartingRecording = false;
        _isTrajectoryActive = false;
        _trajectoryStatus = 'Idle';
      });
      _showSnackBar('Failed to start recording: ${e.message}');
    }
  }

  Future<void> _stopRecording() async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    try {
      setState(() {
        _trajectoryStatus = 'Stopping recording...';
      });
      await _invokeCameraMethod('stopRecording');
      setState(() {
        _trajectoryStatus = 'Preparing video...';
      });
      await _invokeCameraMethod(
        'closeLivePreview',
        null,
        const Duration(seconds: 10),
      );
      String? videoPath;
      try {
        setState(() {
          _trajectoryStatus = 'Preparing video download...';
        });
        await Future<void>.delayed(const Duration(seconds: 2));
        final downloadedPath = await _invokeCameraMethod<String>(
          'downloadLastVideo',
          {if (_activeCaptureId != null) 'captureId': _activeCaptureId},
          const Duration(minutes: 5),
        );
        videoPath = downloadedPath?.toString();
        if (videoPath != null && videoPath.isNotEmpty) {
          setState(() {
            _hasLastVideo = true;
          });
        }
      } on PlatformException catch (e) {
        _showSnackBar('Recorded video is not local yet: ${e.message}');
      } on TimeoutException {
        _showSnackBar('Recorded video download timed out');
      }
      await _stopTrajectorySession(videoPath: videoPath);
    } on PlatformException catch (e) {
      _showSnackBar('Failed to stop recording: ${e.message}');
      await _stopTrajectorySession();
    } on TimeoutException {
      _showSnackBar('Stop recording timed out');
      setState(() {
        _trajectoryStatus = 'Stop timed out';
      });
      await _stopTrajectorySession();
    }
  }

  Future<void> _startTrajectorySession() async {
    final captureId = DateTime.now().toUtc().toIso8601String();
    _activeCaptureId = captureId;
    final source = defaultTargetPlatform == TargetPlatform.iOS
        ? 'orbslam3'
        : 'orbslam3';

    try {
      await platform.invokeMethod('startTrajectorySession', {
        'captureId': captureId,
        'source': source,
      });
    } on PlatformException catch (e) {
      setState(() {
        _isTrajectoryActive = false;
        _trajectoryStatus = 'Unavailable';
      });
      _activeCaptureId = null;
      _showSnackBar('Recording without trajectory: ${e.message}');
    }
  }

  Future<void> _stopTrajectorySession({String? videoPath}) async {
    if (!_isTrajectoryActive && (videoPath == null || videoPath.isEmpty)) {
      return;
    }

    try {
      if (videoPath != null && videoPath.isNotEmpty) {
        setState(() {
          _trajectoryStatus = 'Processing video...';
        });
      }
      final trajectory = await _invokeCameraMethod('stopTrajectorySession', {
        if (videoPath != null && videoPath.isNotEmpty) 'videoPath': videoPath,
      }, const Duration(minutes: 5));
      _setLastTrajectory(trajectory);
      _activeCaptureId = null;
    } on PlatformException catch (e) {
      setState(() {
        _isTrajectoryActive = false;
        _trajectoryStatus = 'Stop failed';
      });
      _activeCaptureId = null;
      _showSnackBar('Failed to stop trajectory: ${e.message}');
    } on TimeoutException {
      setState(() {
        _isTrajectoryActive = false;
        _trajectoryStatus = 'Processing timed out';
      });
      _activeCaptureId = null;
      _showSnackBar('Trajectory processing timed out');
    }
  }

  Future<void> _loadLastTrajectory({required bool showPreview}) async {
    try {
      final trajectory = await platform.invokeMethod('getLastTrajectory');
      _setLastTrajectory(trajectory);
      if (showPreview && mounted && _lastTrajectory != null) {
        _openTrajectoryPreview();
      }
    } on PlatformException catch (e) {
      _showSnackBar('Failed to load trajectory: ${e.message}');
    }
  }

  Future<void> _exportLastTrajectory() async {
    try {
      final trajectory = await platform.invokeMethod('exportLastTrajectory');
      _setLastTrajectory(trajectory);
      _showSnackBar('Trajectory exported');
    } on PlatformException catch (e) {
      _showSnackBar('Failed to export trajectory: ${e.message}');
    }
  }

  Future<void> _shareLastCapture() async {
    try {
      final trajectory = await platform.invokeMethod('shareLastCapture');
      _setLastTrajectory(trajectory);
    } on PlatformException catch (e) {
      _showSnackBar('Failed to share capture: ${e.message}');
    }
  }

  void _setLastTrajectory(dynamic value) {
    if (value is! Map) {
      return;
    }

    setState(() {
      _lastTrajectory = Map<String, dynamic>.from(value);
      _isTrajectoryActive = false;
      final samples = (_lastTrajectory?['trajectory'] as List?)?.length ?? 0;
      final source = _lastTrajectory?['source']?.toString() ?? 'unknown';
      final videoPath = _lastTrajectory?['videoPath']?.toString();
      final metadata = _lastTrajectory?['metadata'];
      final metadataVideoPath = metadata is Map
          ? metadata['videoPath']?.toString()
          : null;
      _hasLastTrajectory = samples > 0;
      _hasLastVideo =
          _hasLastVideo ||
          (videoPath != null && videoPath.isNotEmpty) ||
          (metadataVideoPath != null && metadataVideoPath.isNotEmpty);
      _trajectoryStatus = samples > 0
          ? '$samples samples captured ($source)'
          : _hasLastVideo
          ? 'Video ready, no path captured ($source)'
          : 'No path captured ($source)';
    });
  }

  void _openTrajectoryPreview() {
    final trajectory = _lastTrajectory;
    if (trajectory == null) {
      _showSnackBar('No trajectory captured yet');
      return;
    }

    Navigator.of(context).push(
      MaterialPageRoute(
        builder: (_) => TrajectoryPathPreview(trajectory: trajectory),
      ),
    );
  }

  Future<void> _previewLastVideo() async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    setState(() {
      _isPreparingPreview = true;
    });

    try {
      await platform.invokeMethod('previewLastVideo');
    } on PlatformException catch (e) {
      setState(() {
        _isPreparingPreview = false;
      });
      _showSnackBar('Failed to preview video: ${e.message}');
    }
  }

  Future<void> _switchMode(String mode) async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    try {
      await platform.invokeMethod('switchMode', {'mode': mode});
      setState(() {
        _currentMode = mode;
      });
      _showSnackBar('Switched to $mode mode');
    } on PlatformException catch (e) {
      _showSnackBar('Failed to switch mode: ${e.message}');
    }
  }

  Future<void> _getCameraInfo() async {
    if (!_isConnected) {
      _showSnackBar('Camera not connected');
      return;
    }

    try {
      final info = await platform.invokeMethod('getCameraInfo');
      if (info != null) {
        setState(() {
          _batteryLevel = info['battery'] ?? 'Unknown';
          _storageInfo = info['storage'] ?? 'Unknown';
        });
      }
    } on PlatformException catch (e) {
      _showSnackBar('Failed to get camera info: ${e.message}');
    }
  }

  void _showSnackBar(String message) {
    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(content: Text(message), duration: const Duration(seconds: 2)),
    );
  }

  void _startConnectionTimeout() {
    _connectionTimeout = Timer(const Duration(seconds: 20), () {
      if (!mounted || !_isConnecting || _isConnected) {
        return;
      }

      setState(() {
        _isConnecting = false;
        _connectionStatus = 'Connection timed out';
      });
      _showSnackBar(
        'Connection timed out. Connect to the camera Wi-Fi and try again.',
      );
    });
  }

  @override
  void dispose() {
    _connectionTimeout?.cancel();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text('Insta360 X5 Controller'),
        actions: [
          IconButton(
            icon: const Icon(Icons.info_outline),
            onPressed: _getCameraInfo,
          ),
        ],
      ),
      body: Padding(
        padding: const EdgeInsets.all(16.0),
        child: SingleChildScrollView(
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.stretch,
            children: [
              // Connection Status Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16.0),
                  child: Column(
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text('Status:', style: TextStyle(fontSize: 16)),
                          Row(
                            children: [
                              Container(
                                width: 12,
                                height: 12,
                                decoration: BoxDecoration(
                                  color: _isConnected
                                      ? Colors.green
                                      : Colors.red,
                                  shape: BoxShape.circle,
                                ),
                              ),
                              const SizedBox(width: 8),
                              Text(
                                _connectionStatus,
                                style: const TextStyle(fontSize: 16),
                              ),
                            ],
                          ),
                        ],
                      ),
                      const SizedBox(height: 8),
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          Text('Battery: $_batteryLevel'),
                          Text('Storage: $_storageInfo'),
                        ],
                      ),
                      const SizedBox(height: 8),
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text('Trajectory:'),
                          Text(
                            _trajectoryStatus,
                            style: TextStyle(fontSize: 10),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),
              const SizedBox(height: 16),

              // Connection Buttons
              if (!_isConnected)
                ElevatedButton.icon(
                  onPressed: _isConnecting ? null : _connectCamera,
                  icon: const Icon(Icons.bluetooth),
                  label: Text(
                    _isConnecting ? 'Connecting...' : 'Connect Camera',
                  ),
                  style: ElevatedButton.styleFrom(
                    padding: const EdgeInsets.all(16),
                  ),
                )
              else
                ElevatedButton.icon(
                  onPressed: _disconnectCamera,
                  icon: const Icon(Icons.bluetooth_disabled),
                  label: const Text('Disconnect Camera'),
                  style: ElevatedButton.styleFrom(
                    padding: const EdgeInsets.all(16),
                    backgroundColor: Colors.red,
                  ),
                ),

              const SizedBox(height: 24),

              // Mode Selection
              const Text(
                'Camera Mode:',
                style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
              ),
              const SizedBox(height: 12),
              Wrap(
                spacing: 8,
                children: [
                  ChoiceChip(
                    label: const Text('Photo'),
                    selected: _currentMode == 'Photo',
                    onSelected: _isConnected
                        ? (_) => _switchMode('Photo')
                        : null,
                  ),
                  ChoiceChip(
                    label: const Text('Video'),
                    selected: _currentMode == 'Video',
                    onSelected: _isConnected
                        ? (_) => _switchMode('Video')
                        : null,
                  ),
                  ChoiceChip(
                    label: const Text('Timelapse'),
                    selected: _currentMode == 'Timelapse',
                    onSelected: _isConnected
                        ? (_) => _switchMode('Timelapse')
                        : null,
                  ),
                ],
              ),

              const SizedBox(height: 24),

              // Capture Controls
              const Text(
                'Capture Controls:',
                style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
              ),
              const SizedBox(height: 16),

              // Photo Button
              ElevatedButton.icon(
                onPressed: _isConnected && !_isRecording ? _takePicture : null,
                icon: const Icon(Icons.camera_alt, size: 32),
                label: const Text(
                  'Take Picture',
                  style: TextStyle(fontSize: 18),
                ),
                style: ElevatedButton.styleFrom(
                  padding: const EdgeInsets.all(20),
                  backgroundColor: Colors.blue,
                ),
              ),

              const SizedBox(height: 16),

              // Video Recording Button
              if (!_isRecording)
                ElevatedButton.icon(
                  onPressed: _isConnected && !_isStartingRecording
                      ? _startRecording
                      : null,
                  icon: const Icon(Icons.fiber_manual_record, size: 32),
                  label: Text(
                    _isStartingRecording ? 'Starting...' : 'Start Recording',
                    style: TextStyle(fontSize: 18),
                  ),
                  style: ElevatedButton.styleFrom(
                    padding: const EdgeInsets.all(20),
                    backgroundColor: Colors.red,
                  ),
                )
              else
                ElevatedButton.icon(
                  onPressed: _stopRecording,
                  icon: const Icon(Icons.stop, size: 32),
                  label: const Text(
                    'Stop Recording',
                    style: TextStyle(fontSize: 18),
                  ),
                  style: ElevatedButton.styleFrom(
                    padding: const EdgeInsets.all(20),
                    backgroundColor: Colors.orange,
                  ),
                ),

              const SizedBox(height: 16),

              ElevatedButton.icon(
                onPressed:
                    _isConnected &&
                        _hasLastVideo &&
                        !_isRecording &&
                        !_isPreparingPreview
                    ? _previewLastVideo
                    : null,
                icon: const Icon(Icons.play_circle_outline, size: 32),
                label: Text(
                  _isPreparingPreview
                      ? 'Preparing Preview...'
                      : 'Preview Last Video',
                  style: const TextStyle(fontSize: 18),
                ),
                style: ElevatedButton.styleFrom(
                  padding: const EdgeInsets.all(20),
                  backgroundColor: Colors.green,
                ),
              ),

              const SizedBox(height: 16),

              Row(
                children: [
                  Expanded(
                    child: ElevatedButton.icon(
                      onPressed: _hasLastTrajectory
                          ? () => _loadLastTrajectory(showPreview: true)
                          : null,
                      icon: const Icon(Icons.timeline),
                      label: const Text('View Path'),
                      style: ElevatedButton.styleFrom(
                        padding: const EdgeInsets.all(16),
                      ),
                    ),
                  ),
                  const SizedBox(width: 12),
                  Expanded(
                    child: ElevatedButton.icon(
                      onPressed: _hasLastTrajectory
                          ? _exportLastTrajectory
                          : null,
                      icon: const Icon(Icons.save_alt),
                      label: const Text('Export JSON'),
                      style: ElevatedButton.styleFrom(
                        padding: const EdgeInsets.all(16),
                      ),
                    ),
                  ),
                ],
              ),

              const SizedBox(height: 12),

              ElevatedButton.icon(
                onPressed:
                    (_hasLastTrajectory || _hasLastVideo) && !_isRecording
                    ? _shareLastCapture
                    : null,
                icon: const Icon(Icons.ios_share),
                label: const Text('Share Capture'),
                style: ElevatedButton.styleFrom(
                  padding: const EdgeInsets.all(16),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
