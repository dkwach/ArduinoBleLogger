#include "BleLoggerLibNimBleArduino.h"
#ifdef BLE_LOGGER_BLE_LIB_NIM_BLE_ARDUINO

namespace
{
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

BleLoggerLib::BleLoggerLib():
    _service(),
    _logCharacteristic()
{}

bool BleLoggerLib::begin(const std::string& deviceName,
                         BleLoggerService& loggerService)
{
    BLEDevice::init(deviceName);
    auto* server = BLEDevice::createServer();

    if(!begin(server, loggerService))
        return false;

    auto* advertising = server->getAdvertising();
    advertising->addServiceUUID(BLE_LOGGER_SERVICE_UUID);
#ifdef BLE_LOGGER_BLE_LIB_NIM_BLE_ARDUINO_V1
    advertising->setScanResponse(true);
    advertising->setMinPreferred(0x06);
    advertising->setMaxPreferred(0x12);
#endif
    return advertising->start();
}

bool BleLoggerLib::begin(BLEServer* server,
                         BleLoggerService& loggerService)
{
    _service = server->createService(BLE_LOGGER_SERVICE_UUID);
    _logCharacteristic = _service->createCharacteristic(
        BLE_LOGGER_CHARACTERISTIC_UUID_LOG,
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY,
        BLE_LOGGER_MAX_MESSAGE_LENGTH
    );
    loggerService.handleServiceCreate();

    return _service->start();
}

void BleLoggerLib::setLogMessage(const char* message)
{
    size_t length = boundedStringLength(message);
    _logCharacteristic->setValue(reinterpret_cast<const uint8_t*>(message), length);
}

void BleLoggerLib::updateLogMessage(const char* message)
{
    setLogMessage(message);
    _logCharacteristic->notify();
}

BleLoggerLib ArduinoBleLogger{};
#endif
