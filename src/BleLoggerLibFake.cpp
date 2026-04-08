#include "BleLoggerLibFake.h"
#ifdef BLE_LOGGER_BLE_LIB_FAKE

bool BleLoggerLib::begin(const char* deviceName,
                         BleLoggerService& loggerService)
{
    return false;
}

bool BleLoggerLib::begin(BleLoggerService& loggerService)
{
    return false;
}

bool BleLoggerLib::begin(const std::string& deviceName,
                         BleLoggerService& loggerService)
{
    return false;
}

bool BleLoggerLib::begin(BleLoggerServerFake* server,
                         BleLoggerService& loggerService)
{
    return false;
}

void BleLoggerLib::setLogMessage(const char* message)
{}

void BleLoggerLib::updateLogMessage(const char* message)
{}

BleLoggerLib ArduinoBleLogger{};
#endif
