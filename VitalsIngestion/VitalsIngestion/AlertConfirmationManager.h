#pragma once
#include "VitalsReading.h"
#include "IEventPublisher.h"
#include <unordered_map>
#include <atomic>
#include <mutex>
#include <thread>
#include <chrono>

class AlertConfirmationManager {
public:
    AlertConfirmationManager(IEventPublisher& publisher);
    void startConfirmationWindow(const VitalsReading& reading);
    void confirmSafe(uint32_t patient_id);

private:
    void windowExpiry(uint32_t patient_id, VitalsReading reading);

    IEventPublisher& publisher_;
    std::unordered_map<uint32_t, std::atomic<bool>> confirmed_flags_;
    std::mutex map_mutex_;
};