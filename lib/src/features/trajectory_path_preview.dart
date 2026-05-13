import 'dart:math' as math;

import 'package:flutter/material.dart';

class TrajectoryPathPreview extends StatelessWidget {
  const TrajectoryPathPreview({
    super.key,
    required this.trajectory,
  });

  final Map<String, dynamic> trajectory;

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
            if (exportPath != null) ...[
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
          ],
        ),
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
