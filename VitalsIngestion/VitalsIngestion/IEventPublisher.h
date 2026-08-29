#pragma once
#include "VitalsReading.h"
#include <string>

class IEventPublisher {
public:
    virtual void publish(const VitalsReading& reading, const std::string& reason) = 0;
    virtual ~IEventPublisher() = default;
};