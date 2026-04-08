#pragma once
#include "BleLoggerDefines.h"
#ifdef BLE_LOGGER_BLE_LIB_NIM_BLE_ARDUINO
#include "BleLoggerUuids.h"
#include "BleLoggerService.h"

class BleLoggerLib
{
public:
    BleLoggerLib();

    bool begin(const std::string& deviceName,
               BleLoggerService& loggerService);
    bool begin(BLEServer* server,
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
