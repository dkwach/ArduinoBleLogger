#pragma once
#include "BleLoggerDefines.h"
#if defined(BLE_LOGGER_BLE_LIB_ARDUINO_BLE)
#include "BleLoggerLibArduinoBle.h"
#elif defined(BLE_LOGGER_BLE_LIB_NIM_BLE_ARDUINO)
#include "BleLoggerLibNimBleArduino.h"
#elif defined(BLE_LOGGER_BLE_LIB_ESP32)
#include "BleLoggerLibESP32.h"
#elif defined(BLE_LOGGER_BLE_LIB_FAKE)
#include "BleLoggerLibFake.h"
#else
#error "Unsupported BLE library."
#endif
