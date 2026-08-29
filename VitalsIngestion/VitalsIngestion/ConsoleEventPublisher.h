#pragma once
#include "IEventPublisher.h"

class ConsoleEventPublisher : public IEventPublisher {
public:
    void publish(const VitalsReading& reading, const std::string& reason) override;
};