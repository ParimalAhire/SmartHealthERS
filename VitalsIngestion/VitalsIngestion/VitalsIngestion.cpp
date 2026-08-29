// VitalsIngestion.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include <chrono>
#include "VitalsReading.h"
#include "SafeQueue.h"
#include "UdpListener.h"
#include "WorkerPool.h"
#include "ConsoleEventPublisher.h"
#include "AlertConfirmationManager.h"

int main()
{
    const size_t num_workers = 3;
    std::vector<SafeQueue<VitalsReading>> queue(num_workers);
    //std::thread producer([&q]() {
    //    for (int i = 1; i <= 10; ++i) {
    //        q.push(i);
    //        std::cout << "pushed " << i << "\n";
    //    }
    //});

    //std::thread consumer([&q]() {
    //    int value;
    //    while (q.pop(value)) {
    //        std::cout << "popped " << value << "\n";
    //    }
    //    std::cout << "consumer exiting\n";
    //});

    //producer.join();
    //q.shutdown();
    //consumer.join();

	ConsoleEventPublisher publisher;
	AlertConfirmationManager alert_manager(publisher);

    UdpListener listener(9000,queue);
    WorkerPool worker(queue,alert_manager);

    listener.start();
    worker.start();

    std::cout << "listening on port 9000.. run the sender now\n";
    std::this_thread::sleep_for(std::chrono::seconds(20));

    //VitalsReading r;
    //if (queue.pop(r)) {
    //    std::cout << "patient_id= " << r.patient_id
    //                << " heart_rate= " << r.heart_rate
    //                << " spo2= " << (int)r.spo2
    //                << " timestamp_ms= " << r.timestamp_ms
    //                << " sizeof(VitalsReading) = " << sizeof(VitalsReading) << "\n";
    //        
    //}

    listener.stop();
    worker.stop();

    return 0;
}