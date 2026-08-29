#pragma once
#include "SafeQueue.h"
#include "VitalsReading.h"
#include "PatientState.h"
#include <thread>
#include <vector>
#include <unordered_map>

class WorkerPool {
public:
	WorkerPool(std::vector<SafeQueue<VitalsReading>>& queues);
	void start();
	void stop();
private:
	void workerLoop(size_t worker_index);
	std::vector<SafeQueue<VitalsReading>>& queues_;
	std::vector<std::unordered_map<uint32_t, PatientState>> patient_states_;
	std::vector<std::thread> workers_;
};