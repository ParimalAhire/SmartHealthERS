#include "WorkerPool.h"
#include <iostream>
#include <cmath>

WorkerPool::WorkerPool(std::vector<SafeQueue<VitalsReading>>& queues, AlertConfirmationManager& alert_manager) : queues_(queues), patient_states_(queues.size()), alert_manager_(alert_manager) {
}

void WorkerPool::start() {
	for (size_t i = 0; i < queues_.size(); ++i) {
		workers_.emplace_back(&WorkerPool::workerLoop, this, i);
	}
}

void WorkerPool::stop() {
	for (auto& queue : queues_) {
		queue.shutdown();
	}
	for (auto& worker : workers_) {
		worker.join();
	}
}

void WorkerPool::workerLoop(size_t worker_index) {
	VitalsReading reading;
	while (queues_[worker_index].pop(reading)) {
		PatientState& state = patient_states_[worker_index][reading.patient_id];

		state.readings.push_back(reading);
		if (state.readings.size() > 5) {
			state.readings.pop_front();
		}

		double sum = 0.0;
		for (const auto& r : state.readings) {
			sum += r.heart_rate;
		}
		state.running_avg_hr = sum / state.readings.size();

		if (state.readings.size() < 3) {
			std::cout << "warming up: worker " << worker_index << " patient " << reading.patient_id
				<< " heart_rate=" << reading.heart_rate << "\n";
		}
		else {
			double deviation = std::abs(reading.heart_rate - state.running_avg_hr);

			if (deviation > 30.0) {
				std::cout << "ANOMALY: worker " << worker_index << " patient " << reading.patient_id
					<< " heart_rate=" << reading.heart_rate << "\n";
				alert_manager_.startConfirmationWindow(reading);
			}
			else {
				std::cout << "normal: worker " << worker_index << " patient " << reading.patient_id
					<< " heart_rate=" << reading.heart_rate << "\n";
			}
		}
	}

	std::cout << "worker " << worker_index << " exiting\n";
}