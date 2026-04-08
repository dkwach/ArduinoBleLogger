#include "BleLoggerLibESP32.h"
#ifdef BLE_LOGGER_BLE_LIB_ESP32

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

void BleLoggerLib::begin(const std::string& deviceName,
                         BleLoggerService& loggerService)
{
    BLEDevice::init(deviceName);
    auto* server = BLEDevice::createServer();

    begin(server, loggerService);

    auto* advertising = server->getAdvertising();
    advertising->addServiceUUID(BLE_LOGGER_SERVICE_UUID);
    advertising->setScanResponse(true);
    advertising->setMinPreferred(0x06);
    advertising->setMaxPreferred(0x12);
    advertising->start();
}

void BleLoggerLib::begin(BLEServer* server,
                         BleLoggerService& loggerService)
{
    _service = server->createService(BLE_LOGGER_SERVICE_UUID);

    _logCharacteristic = _service->createCharacteristic(
        BLE_LOGGER_CHARACTERISTIC_UUID_LOG,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
    );
    loggerService.handleServiceCreate();

    _service->start();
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
