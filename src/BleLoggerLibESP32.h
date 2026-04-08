#pragma once
#include "BleLoggerDefines.h"
#ifdef BLE_LOGGER_BLE_LIB_ESP32
#include "BleLoggerUuids.h"
#include "BleLoggerService.h"

class BleLoggerLib
{
public:
    BleLoggerLib();

    void begin(const std::string& deviceName,
               BleLoggerService& loggerService);
    void begin(BLEServer* server,
               BleLoggerService& loggerService);

private:
    friend BleLoggerService;
    void setLogMessage(const char* message);
    void updateLogMessage(const char* message);

    BLEService* _service;
    BLECharacteristic* _logCharacteristic;
};

extern BleLoggerLib ArduinoBleLogger;
#endif
