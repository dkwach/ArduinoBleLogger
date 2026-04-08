#pragma once
#include "BleLoggerDefines.h"
#ifdef BLE_LOGGER_BLE_LIB_ARDUINO_BLE
#include "BleLoggerUuids.h"
#include "BleLoggerService.h"

class BleLoggerLib
{
public:
    bool begin(const char* deviceName,
               BleLoggerService& loggerService);
    bool begin(BleLoggerService& loggerService);

private:
    friend BleLoggerService;
    void setLogMessage(const char* message);
    void updateLogMessage(const char* message);
};

extern BleLoggerLib ArduinoBleLogger;
#endif
