import 'package:flutter/material.dart';
import 'package:sitewalk/src/controller/camera_controller.dart';

class CameraScreen extends StatefulWidget {
  @override
  _CameraScreenState createState() => _CameraScreenState();
}

class _CameraScreenState extends State<CameraScreen> {
  final Insta360Controller _cameraController = Insta360Controller();
  bool _isConnecting = false;
  String _statusMessage = 'Disconnected';
  Map<String, dynamic>? _cameraState;

  @override
  void initState() {
    super.initState();
    _connectToCamera();
  }

  Future<void> _connectToCamera() async {
    setState(() {
      _isConnecting = true;
      _statusMessage = 'Connecting to camera...';
    });

    final connected = await _cameraController.connectToCamera();

    setState(() {
      _isConnecting = false;
      _statusMessage = connected ? 'Connected' : 'Connection failed';
    });

    if (connected) {
      _updateCameraStatus();
    }
  }

  Future<void> _updateCameraStatus() async {
    final status = await _cameraController.getCameraStatus();
    setState(() {
      _cameraState = status;
    });
  }

  Future<void> _takePicture() async {
    setState(() {
      _statusMessage = 'Taking picture...';
    });

    final success = await _cameraController.takePicture();

    setState(() {
      _statusMessage = success ? 'Picture taken!' : 'Failed to take picture';
    });

    if (success) {
      await _updateCameraStatus();
    }
  }

  Future<void> _startRecording() async {
    setState(() {
      _statusMessage = 'Starting recording...';
    });

    final success = await _cameraController.startRecording();

    setState(() {
      _statusMessage = success
          ? 'Recording started!'
          : 'Failed to start recording';
    });

    if (success) {
      await _updateCameraStatus();
    }
  }

  Future<void> _stopRecording() async {
    setState(() {
      _statusMessage = 'Stopping recording...';
    });

    final success = await _cameraController.stopRecording();

    setState(() {
      _statusMessage = success
          ? 'Recording stopped!'
          : 'Failed to stop recording';
    });

    if (success) {
      await _updateCameraStatus();
    }
  }

  Future<void> _switchMode(String mode) async {
    setState(() {
      _statusMessage = 'Switching to $mode mode...';
    });

    final success = await _cameraController.setCameraMode(mode);

    setState(() {
      _statusMessage = success
          ? 'Mode switched to $mode'
          : 'Failed to switch mode';
    });

    if (success) {
      await _updateCameraStatus();
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('Insta360 X5 Controller'),
        backgroundColor: Colors.black,
        actions: [
          IconButton(icon: Icon(Icons.refresh), onPressed: _connectToCamera),
        ],
      ),
      backgroundColor: Colors.black,
      body: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.stretch,
          children: [
            // Status Section
            _buildStatusSection(),
            SizedBox(height: 20),

            // Mode Selection
            _buildModeSection(),
            SizedBox(height: 20),

            // Controls Section
            _buildControlsSection(),
            SizedBox(height: 20),

            // Camera Info
            _buildCameraInfo(),
          ],
        ),
      ),
    );
  }

  Widget _buildStatusSection() {
    return Card(
      color: Colors.grey[900],
      child: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          children: [
            Row(
              children: [
                Icon(
                  _cameraController.isConnected
                      ? Icons.check_circle
                      : Icons.error,
                  color: _cameraController.isConnected
                      ? Colors.green
                      : Colors.red,
                ),
                SizedBox(width: 10),
                Expanded(
                  child: Text(
                    _statusMessage,
                    style: TextStyle(color: Colors.white, fontSize: 16),
                  ),
                ),
              ],
            ),
            if (_isConnecting)
              Padding(
                padding: const EdgeInsets.only(top: 8.0),
                child: LinearProgressIndicator(),
              ),
          ],
        ),
      ),
    );
  }

  Widget _buildModeSection() {
    return Card(
      color: Colors.grey[900],
      child: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(
              'Camera Mode',
              style: TextStyle(
                color: Colors.white,
                fontSize: 16,
                fontWeight: FontWeight.bold,
              ),
            ),
            SizedBox(height: 10),
            Row(
              children: [
                Expanded(
                  child: ElevatedButton(
                    style: ElevatedButton.styleFrom(
                      backgroundColor: _cameraController.cameraMode == 'photo'
                          ? Colors.blue
                          : Colors.grey[700],
                    ),
                    onPressed: () => _switchMode('photo'),
                    child: Text('Photo', style: TextStyle(color: Colors.white)),
                  ),
                ),
                SizedBox(width: 10),
                Expanded(
                  child: ElevatedButton(
                    style: ElevatedButton.styleFrom(
                      backgroundColor: _cameraController.cameraMode == 'video'
                          ? Colors.blue
                          : Colors.grey[700],
                    ),
                    onPressed: () => _switchMode('video'),
                    child: Text('Video', style: TextStyle(color: Colors.white)),
                  ),
                ),
              ],
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildControlsSection() {
    return Card(
      color: Colors.grey[900],
      child: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(
              'Controls',
              style: TextStyle(
                color: Colors.white,
                fontSize: 16,
                fontWeight: FontWeight.bold,
              ),
            ),
            SizedBox(height: 15),
            if (_cameraController.cameraMode == 'photo')
              _buildPhotoControls()
            else
              _buildVideoControls(),
          ],
        ),
      ),
    );
  }

  Widget _buildPhotoControls() {
    return Center(
      child: ElevatedButton(
        style: ElevatedButton.styleFrom(
          backgroundColor: Colors.red,
          padding: EdgeInsets.symmetric(horizontal: 40, vertical: 20),
          shape: CircleBorder(),
        ),
        onPressed: _cameraController.isConnected ? _takePicture : null,
        child: Icon(Icons.camera_alt, size: 40, color: Colors.white),
      ),
    );
  }

  Widget _buildVideoControls() {
    return Row(
      mainAxisAlignment: MainAxisAlignment.spaceEvenly,
      children: [
        if (!_cameraController.isRecording)
          ElevatedButton(
            style: ElevatedButton.styleFrom(
              backgroundColor: Colors.red,
              padding: EdgeInsets.symmetric(horizontal: 30, vertical: 20),
            ),
            onPressed: _cameraController.isConnected ? _startRecording : null,
            child: Row(
              children: [
                Icon(Icons.videocam, color: Colors.white),
                SizedBox(width: 8),
                Text('Start', style: TextStyle(color: Colors.white)),
              ],
            ),
          )
        else
          ElevatedButton(
            style: ElevatedButton.styleFrom(
              backgroundColor: Colors.grey,
              padding: EdgeInsets.symmetric(horizontal: 30, vertical: 20),
            ),
            onPressed: _stopRecording,
            child: Row(
              children: [
                Icon(Icons.stop, color: Colors.white),
                SizedBox(width: 8),
                Text('Stop', style: TextStyle(color: Colors.white)),
              ],
            ),
          ),

        if (_cameraController.isRecording)
          Container(
            padding: EdgeInsets.all(8),
            decoration: BoxDecoration(
              color: Colors.red,
              shape: BoxShape.circle,
            ),
            child: Text(
              'REC',
              style: TextStyle(
                color: Colors.white,
                fontWeight: FontWeight.bold,
              ),
            ),
          ),
      ],
    );
  }

  Widget _buildCameraInfo() {
    if (_cameraState == null) return SizedBox();

    return Card(
      color: Colors.grey[900],
      child: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(
              'Camera Info',
              style: TextStyle(
                color: Colors.white,
                fontSize: 16,
                fontWeight: FontWeight.bold,
              ),
            ),
            SizedBox(height: 10),
            if (_cameraState?['state'] != null)
              ..._cameraState!['state'].entries
                  .map(
                    (entry) => Padding(
                      padding: const EdgeInsets.symmetric(vertical: 2.0),
                      child: Text(
                        '${entry.key}: ${entry.value}',
                        style: TextStyle(color: Colors.white70),
                      ),
                    ),
                  )
                  .toList(),
          ],
        ),
      ),
    );
  }
}
