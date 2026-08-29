#pragma once
#include "SafeQueue.h"
#include "VitalsReading.h"
#include <thread>

class WorkerPool {
public:
	WorkerPool(SafeQueue<VitalsReading>& queue);
	void start();
	void stop();
private:
	void workerLoop();
	SafeQueue<VitalsReading>& queue_;
	std::thread worker_;
};