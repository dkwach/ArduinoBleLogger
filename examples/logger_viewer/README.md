# BLE Logger Viewer

A small Flutter/Dart app that scans for BLE peripherals exposing the Arduino logger service and prints emitted logs line-by-line.

## UUIDs expected

- Service: `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
- Log characteristic: `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`

These match `ArduinoBleLogger/src/BleLoggerUuids.h`.

## Notes

- The app listens to notifications and appends UTF-8 decoded lines to the log list.
- It keeps a partial trailing chunk if a notification ends mid-line.
