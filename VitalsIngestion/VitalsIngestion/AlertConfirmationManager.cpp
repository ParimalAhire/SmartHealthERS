#include "AlertConfirmationManager.h"

AlertConfirmationManager::AlertConfirmationManager(IEventPublisher& publisher) : publisher_(publisher) {
}

void AlertConfirmationManager::startConfirmationWindow(const VitalsReading& reading) {
    {
        std::lock_guard<std::mutex> lock(map_mutex_);
        confirmed_flags_.emplace(reading.patient_id, false);
    }

    std::thread(&AlertConfirmationManager::windowExpiry, this, reading.patient_id, reading).detach();
}

void AlertConfirmationManager::confirmSafe(uint32_t patient_id) {
    std::lock_guard<std::mutex> lock(map_mutex_);
    auto it = confirmed_flags_.find(patient_id);
    if (it != confirmed_flags_.end()) {
        it->second = true;
    }
}

void AlertConfirmationManager::windowExpiry(uint32_t patient_id, VitalsReading reading) {
    std::this_thread::sleep_for(std::chrono::seconds(5));

    bool wasConfirmed = false;
    {
        std::lock_guard<std::mutex> lock(map_mutex_);
        auto it = confirmed_flags_.find(patient_id);
        if (it != confirmed_flags_.end()) {
            wasConfirmed = it->second.load();
            confirmed_flags_.erase(it);
        }
    }

    if (!wasConfirmed) {
        publisher_.publish(reading, "anomaly unconfirmed after grace window");
    }
}