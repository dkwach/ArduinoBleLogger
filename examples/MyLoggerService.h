#pragma once
#include <ArduinoBleLogger.h>

class MyLoggerService : public BleLoggerService
{
public:
  void handleServiceCreate() override {
    setLogMessage("logger initialized");
  }

  void checkSerialAndLog() {
    if (Serial.available()) {
      static char buffer[BLE_LOGGER_MAX_MESSAGE_LENGTH + 1];
      size_t len = Serial.readBytesUntil('\n', buffer, BLE_LOGGER_MAX_MESSAGE_LENGTH);
      buffer[len] = '\0';
      Serial.print("Echo: ");
      Serial.println(buffer);
      if (len > 0) {
        updateLogMessage(buffer);
      }
    }
  }
};
