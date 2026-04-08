#pragma once
#include "BleLoggerDefinesArduino.h"

class BleLoggerService
{
public:
    virtual void handleServiceCreate();

    virtual ~BleLoggerService() = default;

protected:
    void setLogMessage(const char* message);
    void updateLogMessage(const char* message);
};
