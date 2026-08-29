#pragma comment(lib,"Ws2_32.lib")
#include "UdpListener.h"
#include <iostream>
#include <cstring>

UdpListener::UdpListener(uint16_t port, std::vector<SafeQueue<VitalsReading>>& queues) :port_(port), queues_(queues) {
}

void UdpListener::start() {
	thread_ = std::thread(&UdpListener::run, this);
}

void UdpListener::run() {
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	sockfd_ = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(port_);

	bind(sockfd_, (sockaddr*)&addr, sizeof(addr));

	char buffer[256];
	while (true) {
		int bytesReceived = recvfrom(sockfd_, buffer, sizeof(buffer), 0, nullptr, nullptr);
		if (bytesReceived <= 0) { break; }

		VitalsReading reading;
		memcpy(&reading, buffer, sizeof(VitalsReading));
		size_t worker_index = reading.patient_id % queues_.size();
		queues_[worker_index].push(reading);

		std::cout << "received " << bytesReceived << "bytes\n";
	}
}

void UdpListener::stop() {
	closesocket(sockfd_);
	thread_.join();
}