# Arduino BLE Logger

Bluetooth Low Energy (BLE) library for emitting log messages from an Arduino device.

## Supported characteristics

- Log Message (read + notify)

The library exposes a `BleLoggerService` base class and a global `ArduinoBleLogger` instance, similarly to `ArduinoBleBattery`.

## Supported BLE stacks

- `ArduinoBLE`
- `NimBLE-Arduino`
- ESP32 `BLEDevice`
- `FAKE` fallback for native/non-Arduino builds

## Quick usage

```cpp
#include <ArduinoBleLogger.h>

class MyLoggerService : public BleLoggerService {
public:
  void handleServiceCreate() override {
    setLogMessage("logger ready");
  }

  void logTick(unsigned long tick) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "tick=%lu", tick);
    updateLogMessage(buffer);
  }
};
```

See `examples/basic/basic.ino` for a complete sketch.
