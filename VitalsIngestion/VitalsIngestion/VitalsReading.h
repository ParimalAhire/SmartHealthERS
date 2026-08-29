#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct VitalsReading {
	uint32_t patient_id;
	uint16_t heart_rate;
	uint8_t spo2;
	uint64_t timestamp_ms;
};
#pragma pack(pop)