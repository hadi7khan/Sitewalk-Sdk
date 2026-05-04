// camera_controller.dart
import 'dart:convert';
import 'package:http/http.dart' as http;

class Insta360Controller {
  static const String baseUrl = 'http://192.168.42.1:80';

  // Camera status
  bool _isConnected = false;
  bool _isRecording = false;
  String _cameraMode = 'photo';

  // Connection methods
  Future<bool> connectToCamera() async {
    try {
      final response = await http.get(Uri.parse('$baseUrl/osc/state'));
      if (response.statusCode == 200) {
        _isConnected = true;
        return true;
      }
    } catch (e) {
      print('Connection error: $e');
    }
    return false;
  }

  // Take picture
  Future<bool> takePicture() async {
    if (!_isConnected) return false;

    try {
      final response = await http.post(
        Uri.parse('$baseUrl/osc/commands/execute'),
        headers: {'Content-Type': 'application/json'},
        body: json.encode({'name': 'camera.takePicture'}),
      );

      return response.statusCode == 200;
    } catch (e) {
      print('Take picture error: $e');
      return false;
    }
  }

  // Start recording video
  Future<bool> startRecording() async {
    if (!_isConnected) return false;

    try {
      final response = await http.post(
        Uri.parse('$baseUrl/osc/commands/execute'),
        headers: {'Content-Type': 'application/json'},
        body: json.encode({'name': 'camera.startCapture'}),
      );

      if (response.statusCode == 200) {
        _isRecording = true;
        return true;
      }
    } catch (e) {
      print('Start recording error: $e');
    }
    return false;
  }

  // Stop recording video
  Future<bool> stopRecording() async {
    if (!_isConnected || !_isRecording) return false;

    try {
      final response = await http.post(
        Uri.parse('$baseUrl/osc/commands/execute'),
        headers: {'Content-Type': 'application/json'},
        body: json.encode({'name': 'camera.stopCapture'}),
      );

      if (response.statusCode == 200) {
        _isRecording = false;
        return true;
      }
    } catch (e) {
      print('Stop recording error: $e');
    }
    return false;
  }

  // Get camera status
  Future<Map<String, dynamic>?> getCameraStatus() async {
    if (!_isConnected) return null;

    try {
      final response = await http.get(Uri.parse('$baseUrl/osc/state'));
      if (response.statusCode == 200) {
        return json.decode(response.body);
      }
    } catch (e) {
      print('Get status error: $e');
    }
    return null;
  }

  // Switch between photo and video mode
  Future<bool> setCameraMode(String mode) async {
    if (!_isConnected) return false;

    try {
      final response = await http.post(
        Uri.parse('$baseUrl/osc/commands/execute'),
        headers: {'Content-Type': 'application/json'},
        body: json.encode({
          'name': 'camera.setOptions',
          'parameters': {
            'options': {'captureMode': mode},
          },
        }),
      );

      if (response.statusCode == 200) {
        _cameraMode = mode;
        return true;
      }
    } catch (e) {
      print('Set mode error: $e');
    }
    return false;
  }

  // Getters
  bool get isConnected => _isConnected;
  bool get isRecording => _isRecording;
  String get cameraMode => _cameraMode;
}
