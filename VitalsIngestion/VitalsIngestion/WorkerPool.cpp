#include "WorkerPool.h"
#include <iostream>

WorkerPool::WorkerPool(SafeQueue<VitalsReading>& queue) : queue_(queue) {
}

void WorkerPool::start() {
	worker_ = std::thread(&WorkerPool::workerLoop, this);
}

void WorkerPool::stop() {
	queue_.shutdown();
	worker_.join();
}

void WorkerPool::workerLoop() {
	VitalsReading reading;
	while (queue_.pop(reading)) {
		if (reading.heart_rate > 200) {
			std::cout << "ANOMALY: patient " << reading.patient_id
				<< " heart_rate=" << reading.heart_rate << "\n";
		} else {
			std::cout << "normal: patient " << reading.patient_id
				<< " heart_rate=" << reading.heart_rate << "\n";
		}
	}
	std::cout << "consumer exiting\n";
}