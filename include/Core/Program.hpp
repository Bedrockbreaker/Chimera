#pragma once

#include <condition_variable>
#include <functional>
#include <thread>
#include <vector>

class Program
{
public:
	static Program Instance;

private:
	std::vector<std::thread> WaitThreads;

	std::vector<std::function<void()>> OnQuitListeners;

	std::mutex WaitMutex;

	std::condition_variable WaitCondition;

	std::thread WaitThread;

	std::atomic<bool> bRunning { true };

	int32_t exitCode = 0;

	std::string errorMessage;

public:
	Program();

	~Program();

	void WaitForQuit();

	void Quit();

	void Quit(int32_t exitCode, std::string_view errorMessage);

	void AddThreadToWait(std::thread&& thread);

	bool IsRunning() const { return bRunning; }

	const std::pair<int32_t, std::string> GetExit() const { return { exitCode, errorMessage }; }

	void AddOnQuitListener(std::function<void()> callback) { OnQuitListeners.emplace_back(std::move(callback)); }

private:
	void Wait();
};

inline Program Program::Instance;

[[noreturn]]
void QuitImmediate(int32_t exitCode, std::string_view errorMessage);
