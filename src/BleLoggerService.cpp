#include "BleLoggerService.h"
#include "ArduinoBleLogger.h"

void BleLoggerService::handleServiceCreate()
{}

void BleLoggerService::setLogMessage(const char* message)
{
    ArduinoBleLogger.setLogMessage(message);
}

void BleLoggerService::updateLogMessage(const char* message)
{
    ArduinoBleLogger.updateLogMessage(message);
}
