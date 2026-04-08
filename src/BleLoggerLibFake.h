#pragma once
#include "BleLoggerDefines.h"
#ifdef BLE_LOGGER_BLE_LIB_FAKE
#include "BleLoggerUuids.h"
#include "BleLoggerService.h"
#include <string>

using BleLoggerServerFake = int;

class BleLoggerLib
{
public:
    bool begin(const char* deviceName,
               BleLoggerService& loggerService);
    bool begin(BleLoggerService& loggerService);
    bool begin(const std::string& deviceName,
               BleLoggerService& loggerService);
    bool begin(BleLoggerServerFake* server,
               BleLoggerService& loggerService);

private:
    friend BleLoggerService;
    void setLogMessage(const char* message);
    void updateLogMessage(const char* message);
};

extern BleLoggerLib ArduinoBleLogger;
#endif
