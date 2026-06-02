import 'dart:io';
import 'dart:math' as math;

import 'package:flutter/material.dart';

class TrajectoryPathPreview extends StatelessWidget {
  const TrajectoryPathPreview({
    super.key,
    required this.trajectory,
  });

  final Map<String, dynamic> trajectory;

  List<String> _imagePaths() {
    // Prefer the flat imagePaths list; fall back to extracting from imageSamples.
    final flat = trajectory['imagePaths'];
    if (flat is List) {
      final paths = flat.whereType<String>().where((p) => p.isNotEmpty).toList();
      if (paths.isNotEmpty) return paths;
    }
    final samples = trajectory['imageSamples'];
    if (samples is List) {
      return samples
          .whereType<Map>()
          .map((s) => s['path']?.toString() ?? '')
          .where((p) => p.isNotEmpty)
          .toList();
    }
    // Also check inside nested metadata map.
    final meta = trajectory['metadata'];
    if (meta is Map) {
      final metaFlat = meta['imagePaths'];
      if (metaFlat is List) {
        final paths =
            metaFlat.whereType<String>().where((p) => p.isNotEmpty).toList();
        if (paths.isNotEmpty) return paths;
      }
      final metaSamples = meta['imageSamples'];
      if (metaSamples is List) {
        return metaSamples
            .whereType<Map>()
            .map((s) => s['path']?.toString() ?? '')
            .where((p) => p.isNotEmpty)
            .toList();
      }
    }
    return const [];
  }

  @override
  Widget build(BuildContext context) {
    final coordinates = (trajectory['coordinates'] as List? ?? const [])
        .whereType<Map>()
        .map((point) {
      final x = (point['x'] as num?)?.toDouble();
      final y = (point['y'] as num?)?.toDouble();
      if (x == null || y == null) {
        return null;
      }
      return Offset(x.clamp(0, 1), y.clamp(0, 1));
    }).whereType<Offset>().toList(growable: false);

    final samples = trajectory['trajectory'] as List? ?? const [];
    final source = trajectory['source']?.toString() ?? 'unknown';
    final exportPath = trajectory['exportPath']?.toString();
    final imagePaths = _imagePaths();

    return Scaffold(
      appBar: AppBar(title: const Text('Trajectory Preview')),
      body: Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.stretch,
          children: [
            Row(
              mainAxisAlignment: MainAxisAlignment.spaceBetween,
              children: [
                Text('Source: $source'),
                Text('${samples.length} samples'),
              ],
            ),
            if (exportPath != null && exportPath.isNotEmpty) ...[
              const SizedBox(height: 8),
              Text(
                exportPath,
                maxLines: 2,
                overflow: TextOverflow.ellipsis,
                style: Theme.of(context).textTheme.bodySmall,
              ),
            ],
            const SizedBox(height: 16),
            Expanded(
              child: DecoratedBox(
                decoration: BoxDecoration(
                  color: const Color(0xFFF5F6F8),
                  border: Border.all(color: const Color(0xFFD9DEE7)),
                  borderRadius: BorderRadius.circular(8),
                ),
                child: CustomPaint(
                  painter: _TrajectoryPainter(coordinates),
                  child: coordinates.isEmpty
                      ? const Center(child: Text('No coordinates captured yet'))
                      : const SizedBox.expand(),
                ),
              ),
            ),
            ..._buildImageSection(context, imagePaths),
          ],
        ),
      ),
    );
  }

  List<Widget> _buildImageSection(
      BuildContext context, List<String> imagePaths) {
    // Show extraction warning from metadata when no images were produced.
    final meta = trajectory['metadata'];
    final warning = meta is Map ? meta['imageExtractionWarning']?.toString() : null;
    final imageCount = meta is Map ? (meta['imageCount'] as num?)?.toInt() : null;

    if (imagePaths.isEmpty) {
      final message = warning != null
          ? 'No images extracted: $warning'
          : imageCount != null
              ? 'Image extraction ran but saved 0 of $imageCount expected frames.'
              : 'No images were extracted for this capture.';
      return [
        const SizedBox(height: 16),
        Container(
          padding: const EdgeInsets.all(12),
          decoration: BoxDecoration(
            color: const Color(0xFFFFF8E1),
            border: Border.all(color: const Color(0xFFFFCC02)),
            borderRadius: BorderRadius.circular(8),
          ),
          child: Row(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              const Icon(Icons.warning_amber_rounded,
                  color: Color(0xFFF59F00), size: 18),
              const SizedBox(width: 8),
              Expanded(
                child: Text(message,
                    style: const TextStyle(fontSize: 13)),
              ),
            ],
          ),
        ),
      ];
    }

    return [
      const SizedBox(height: 16),
      Row(
        mainAxisAlignment: MainAxisAlignment.spaceBetween,
        children: [
          Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              const Text(
                'Walk Images',
                style: TextStyle(fontSize: 16, fontWeight: FontWeight.bold),
              ),
              Text(
                meta is Map
                    ? (meta['imageProjection']?.toString() == 'equirectangular'
                        ? '360° equirectangular'
                        : 'raw fisheye — 360° stitching unavailable')
                    : '',
                style: Theme.of(context)
                    .textTheme
                    .bodySmall
                    ?.copyWith(color: const Color(0xFF888888)),
              ),
            ],
          ),
          Text(
            '${imagePaths.length} frames',
            style: Theme.of(context).textTheme.bodySmall,
          ),
        ],
      ),
      const SizedBox(height: 8),
      SizedBox(
        height: 160,
        child: ListView.separated(
          scrollDirection: Axis.horizontal,
          itemCount: imagePaths.length,
          separatorBuilder: (_, __) => const SizedBox(width: 8),
          itemBuilder: (context, index) {
            final file = File(imagePaths[index]);
            return GestureDetector(
              onTap: () => Navigator.of(context).push(
                MaterialPageRoute(
                  builder: (_) => _ImageFullscreen(
                    paths: imagePaths,
                    initialIndex: index,
                  ),
                ),
              ),
              child: ClipRRect(
                borderRadius: BorderRadius.circular(8),
                child: file.existsSync()
                    ? Image.file(
                        file,
                        width: 284,
                        height: 160,
                        fit: BoxFit.cover,
                        // Decode at 2× display size to avoid ~32 MB per thumbnail.
                        cacheWidth: 568,
                        cacheHeight: 320,
                        frameBuilder: (ctx, child, frame, _) => frame == null
                            ? const SizedBox(
                                width: 284,
                                height: 160,
                                child: Center(
                                  child: CircularProgressIndicator(
                                      strokeWidth: 2),
                                ),
                              )
                            : child,
                        errorBuilder: (_, __, ___) =>
                            _imagePlaceholder(index),
                      )
                    : _imagePlaceholder(index),
              ),
            );
          },
        ),
      ),
    ];
  }

  Widget _imagePlaceholder(int index) {
    return Container(
      width: 284,
      height: 160,
      color: const Color(0xFFE1E5EC),
      child: Center(
        child: Text(
          'Frame $index\n(not found)',
          textAlign: TextAlign.center,
          style: const TextStyle(color: Color(0xFF888888), fontSize: 12),
        ),
      ),
    );
  }
}

class _ImageFullscreen extends StatefulWidget {
  const _ImageFullscreen({required this.paths, required this.initialIndex});
  final List<String> paths;
  final int initialIndex;

  @override
  State<_ImageFullscreen> createState() => _ImageFullscreenState();
}

class _ImageFullscreenState extends State<_ImageFullscreen> {
  late final PageController _controller;
  late int _current;

  @override
  void initState() {
    super.initState();
    _current = widget.initialIndex;
    _controller = PageController(initialPage: widget.initialIndex);
  }

  @override
  void dispose() {
    _controller.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.black,
      appBar: AppBar(
        backgroundColor: Colors.black,
        foregroundColor: Colors.white,
        title: Text('${_current + 1} / ${widget.paths.length}'),
      ),
      body: PageView.builder(
        controller: _controller,
        itemCount: widget.paths.length,
        onPageChanged: (i) => setState(() => _current = i),
        itemBuilder: (context, index) {
          final file = File(widget.paths[index]);
          return InteractiveViewer(
            child: Center(
              child: file.existsSync()
                  ? Image.file(file, fit: BoxFit.contain)
                  : const Text(
                      'Image not found',
                      style: TextStyle(color: Colors.white),
                    ),
            ),
          );
        },
      ),
    );
  }
}

class _TrajectoryPainter extends CustomPainter {
  _TrajectoryPainter(this.points);

  final List<Offset> points;

  @override
  void paint(Canvas canvas, Size size) {
    final gridPaint = Paint()
      ..color = const Color(0xFFE1E5EC)
      ..strokeWidth = 1;
    for (var i = 1; i < 4; i++) {
      final dx = size.width * i / 4;
      final dy = size.height * i / 4;
      canvas.drawLine(Offset(dx, 0), Offset(dx, size.height), gridPaint);
      canvas.drawLine(Offset(0, dy), Offset(size.width, dy), gridPaint);
    }

    if (points.isEmpty) {
      return;
    }

    final scaled = points
        .map((point) => Offset(point.dx * size.width, point.dy * size.height))
        .toList(growable: false);

    if (scaled.length > 1) {
      final path = Path()..moveTo(scaled.first.dx, scaled.first.dy);
      for (final point in scaled.skip(1)) {
        path.lineTo(point.dx, point.dy);
      }
      canvas.drawPath(
        path,
        Paint()
          ..color = const Color(0xFF1769E0)
          ..style = PaintingStyle.stroke
          ..strokeWidth = math.max(3, size.shortestSide * 0.008)
          ..strokeCap = StrokeCap.round
          ..strokeJoin = StrokeJoin.round,
      );
    }

    final markerRadius = math.max(5, size.shortestSide * 0.014);
    canvas.drawCircle(
      scaled.first,
      markerRadius.toDouble(),
      Paint()..color = const Color(0xFF12A150),
    );
    canvas.drawCircle(
      scaled.last,
      markerRadius.toDouble(),
      Paint()..color = const Color(0xFFE03131),
    );
  }

  @override
  bool shouldRepaint(covariant _TrajectoryPainter oldDelegate) {
    return oldDelegate.points != points;
  }
}
