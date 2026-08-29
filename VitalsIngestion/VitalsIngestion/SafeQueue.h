#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

template <typename T>
class SafeQueue {
public:
	void push(T item);
	bool pop(T &out);
	void shutdown();

private:
	std::queue<T> queue_;
	std::mutex mutex_;
	std::condition_variable cv_;
	std::atomic<bool> shutting_down_{ false };
};

template <typename T>
void SafeQueue<T>::push(T item) {
	std::lock_guard<std::mutex> lock(mutex_);
	queue_.push(item);
	cv_.notify_one();
}

template <typename T>
bool SafeQueue<T>::pop(T& out) {
	std::unique_lock<std::mutex> lock(mutex_);
	cv_.wait(lock, [this] {return !queue_.empty() || shutting_down_; });

	if (queue_.empty()) { return false; }

	out = queue_.front();
	queue_.pop();
	return true;
}

template <typename T>
void SafeQueue<T>::shutdown() {
	std::lock_guard<std::mutex> lock(mutex_);
	shutting_down_ = true;
	cv_.notify_all();
}