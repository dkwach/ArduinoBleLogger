#include <Arduino.h>
#include <ArduinoBleLogger.h>
#include "../MyLoggerService.h"

MyLoggerService loggerService{};

void setup() {
  Serial.begin(115200);
  while (!Serial);

  ArduinoBleLogger.begin("Arduino BLE Logger", loggerService);
  Serial.println("Connect and type something in the serial monitor to emulate logging over BLE");
}

void loop() {
#ifdef BLE_LOGGER_LIB_ARDUINO_BLE
  BLE.poll();
#endif
  loggerService.checkSerialAndLog();
}
