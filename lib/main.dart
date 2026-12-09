import 'package:flutter/material.dart';

void main() => runApp(const MaterialApp(home: DpiPage()));

class DpiPage extends StatelessWidget {
  const DpiPage({super.key});

  @override
  Widget build(BuildContext context) {
    final ratio = MediaQuery.devicePixelRatioOf(context);
    final size = MediaQuery.sizeOf(context);
    // ignore: avoid_print
    print('devicePixelRatio=$ratio logicalSize=$size');
    return Scaffold(
      body: Center(
        child: Text(
          'devicePixelRatio: $ratio  logical size: $size',
          style: const TextStyle(fontSize: 32),
          textAlign: TextAlign.center,
        ),
      ),
    );
  }
}
