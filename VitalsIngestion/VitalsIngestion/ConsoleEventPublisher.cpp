#include "ConsoleEventPublisher.h"
#include <iostream>

void ConsoleEventPublisher::publish(const VitalsReading& reading, const std::string& reason) {
    std::cout << "EVENT PUBLISHED: patient " << reading.patient_id
        << " heart_rate=" << reading.heart_rate
        << " reason=" << reason << "\n";
}