#pragma once

#include <chrono>

class Stopwatch
{
private:
	std::chrono::time_point<std::chrono::high_resolution_clock> start_time;

public:
	void start();

	std::chrono::duration<double, std::milli> time() const;
};
