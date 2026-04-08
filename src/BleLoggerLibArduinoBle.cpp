#include "BleLoggerLibArduinoBle.h"
#ifdef BLE_LOGGER_BLE_LIB_ARDUINO_BLE

namespace
{
BLEService service(BLE_LOGGER_SERVICE_UUID);
BLECharacteristic logCharacteristic(
    BLE_LOGGER_CHARACTERISTIC_UUID_LOG,
    BLERead | BLENotify,
    BLE_LOGGER_MAX_MESSAGE_LENGTH
);

size_t boundedStringLength(const char* message)
{
    if (!message)
        return 0;

    size_t length = 0;
    while (length < BLE_LOGGER_MAX_MESSAGE_LENGTH && message[length] != '\0')
        ++length;

    return length;
}
}

bool BleLoggerLib::begin(const char* deviceName,
                         BleLoggerService& loggerService)
{
    if (!BLE.begin())
        return false;

    BLE.setLocalName(deviceName);
    BLE.setDeviceName(deviceName);

    if (!begin(loggerService))
        return false;

    return BLE.advertise();
}

bool BleLoggerLib::begin(BleLoggerService& loggerService)
{
    service.addCharacteristic(logCharacteristic);

    loggerService.handleServiceCreate();

    BLE.addService(service);
    return BLE.setAdvertisedService(service);
}

void BleLoggerLib::setLogMessage(const char* message)
{
    size_t length = boundedStringLength(message);
    logCharacteristic.setValue(reinterpret_cast<const uint8_t*>(message), length);
}

void BleLoggerLib::updateLogMessage(const char* message)
{
    setLogMessage(message);
}

BleLoggerLib ArduinoBleLogger{};
#endif
