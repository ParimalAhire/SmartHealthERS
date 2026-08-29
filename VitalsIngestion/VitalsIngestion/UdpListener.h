#pragma once
#include <cstdint>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "SafeQueue.h"
#include "VitalsReading.h"
#include <vector>

class UdpListener {
public:
	UdpListener(uint16_t port, std::vector<SafeQueue<VitalsReading>>& queues);
	void start();
	void stop();

private:
	void run();
	uint16_t port_;
	std::vector<SafeQueue<VitalsReading>>& queues_;
	SOCKET sockfd_;
	std::thread thread_;
};