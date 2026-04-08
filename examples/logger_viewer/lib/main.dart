import 'package:ble_backend_factory/ble_central.dart';
import 'package:ble_backend_screens/scanner_screen.dart';
import 'package:ble_backend_screens/status_screen.dart';
import 'package:flutter/material.dart';

import 'log_screen.dart';

void main() {
  runApp(const LoggerViewerApp());
}

class LoggerViewerApp extends StatelessWidget {
  const LoggerViewerApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'BLE Logger Viewer',
      theme: ThemeData(
        useMaterial3: true,
        colorScheme: ColorScheme.fromSeed(seedColor: Colors.indigo),
      ),
      home: ScannerScreen(
        bleCentral: bleCentral,
        bleScanner: bleCentral.createScanner(serviceIds: [loggerServiceUuid]),
        createStatusScreen: (bleCentral) => StatusScreen(bleCentral: bleCentral),
        createPeripheralScreen: (blePeripheral) => LogScreen(
          bleConnector: blePeripheral.createConnector(),
          blePeripheral: blePeripheral,
        ),
      ),
      debugShowCheckedModeBanner: false,
    );
  }
}
