#include "Stopwatch.hpp"

void Stopwatch::start()
{
	start_time = std::chrono::high_resolution_clock::now();
}

std::chrono::duration<double, std::milli> Stopwatch::time() const
{
	return std::chrono::high_resolution_clock::now() - start_time;
}
