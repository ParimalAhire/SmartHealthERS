#pragma once
#include <cstdint>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "SafeQueue.h"
#include "VitalsReading.h"

class UdpListener {
public:
	UdpListener(uint16_t port, SafeQueue<VitalsReading> &queue);
	void start();
	void stop();

private:
	void run();
	uint16_t port_;
	SafeQueue<VitalsReading>& queue_;
	SOCKET sockfd_;
	std::thread thread_;
};