#pragma once
#include <chrono>

class Timer {
public:
	using clock = std::chrono::steady_clock;

	Timer() : last_(clock::now()) {}

	float delta_time() {
		auto now = clock::now();
		std::chrono::duration<float> diff = now - last_;
		last_ = now;
		return diff.count();
	}

private:
	clock::time_point last_;
};