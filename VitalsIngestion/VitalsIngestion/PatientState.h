#pragma once

#include "VitalsReading.h"
#include <deque>

struct PatientState {
	std::deque<VitalsReading> readings;
	double running_avg_hr = 0.0;
};