import 'dart:async';

import 'package:ble_backend/ble_connector.dart';
import 'package:ble_backend/ble_peripheral.dart';
import 'package:flutter/material.dart';

import 'ble_string_serial.dart';


const loggerServiceUuid = '6E400001-B5A3-F393-E0A9-E50E24DCCA9E';
const loggerCharacteristicUuid = '6E400003-B5A3-F393-E0A9-E50E24DCCA9E';

class LogScreen extends StatefulWidget {
  const LogScreen({
    required this.bleConnector,
    required this.blePeripheral,
    super.key,
  });

  final BleConnector bleConnector;
  final BlePeripheral blePeripheral;

  @override
  State<LogScreen> createState() => _LogScreenState();
}

class _LogScreenState extends State<LogScreen> {
  StreamSubscription? _connectorSubscription;
  StreamSubscription<String>? _lineSubscription;
  BleStringSerial? _loggerSerial;
  final List<String> _lines = <String>[];

  BleConnector get _bleConnector => widget.bleConnector;

  @override
  void initState() {
    super.initState();
    _connectorSubscription =
        _bleConnector.stateStream.listen(_onConnectionStateChanged);
    _bleConnector.connect();
  }

  Future<void> _onConnectionStateChanged(BleConnectorStatus state) async {
    if (!mounted) return;

    if (state == BleConnectorStatus.connected) {
      await _startListening();
    } else if (state == BleConnectorStatus.disconnected) {
      await _stopListening();
      setState(() {
        _lines.add('[info] disconnected');
      });
    }
  }

  Future<void> _startListening() async {
    await _stopListening();

    final serial = _bleConnector.createSerial(
      serviceId: loggerServiceUuid,
      rxCharacteristicId: loggerCharacteristicUuid,
      txCharacteristicId: loggerCharacteristicUuid,
    );

    final loggerSerial = BleStringSerial(bleSerial: serial);
    _lineSubscription = loggerSerial.stringStream.listen((line) {
      if (!mounted) return;
      setState(() {
        _lines.add(line);
        if (_lines.length > 1000) {
          _lines.removeRange(0, _lines.length - 1000);
        }
      });
    });

    await loggerSerial.startNotifications();
    _loggerSerial = loggerSerial;

    if (!mounted) return;
    setState(() {
      _lines.add('[info] connected, notifications started');
    });
  }

  Future<void> _stopListening() async {
    final loggerSerial = _loggerSerial;
    _loggerSerial = null;
  await _lineSubscription?.cancel();
  _lineSubscription = null;
    if (loggerSerial == null) return;

    await loggerSerial.stopNotifications();
    loggerSerial.dispose();
  }

  @override
  void dispose() {
    () async {
      await _stopListening();
      await _connectorSubscription?.cancel();
      await _bleConnector.disconnect();
    }.call();
    _bleConnector.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text(widget.blePeripheral.name ?? 'BLE logger'),
        actions: [
          IconButton(
            icon: const Icon(Icons.delete_sweep_outlined),
            onPressed: () => setState(_lines.clear),
            tooltip: 'Clear logs',
          ),
        ],
      ),
      body: _lines.isEmpty
          ? const Center(child: Text('Waiting for logs...'))
          : ListView.builder(
              padding: const EdgeInsets.all(12),
              itemCount: _lines.length,
              itemBuilder: (context, index) => SelectableText(_lines[index]),
            ),
    );
  }
}
