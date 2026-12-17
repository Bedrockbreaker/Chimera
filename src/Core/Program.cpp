#include "Core/Program.hpp"

#include <iostream>
#include <print>

Program::Program()
{
	WaitThread = std::thread(&Program::Wait, this);
}

Program::~Program()
{
	// WaitThread.join();
}

void Program::WaitForQuit()
{
	if (WaitThread.joinable()) WaitThread.join();
}

void Program::Quit()
{
	Quit(0, "");
}

void Program::Quit(int32_t exitCode, std::string_view errorMessage)
{
	{
		std::lock_guard<std::mutex> lock(WaitMutex);
		this->exitCode = exitCode;
		this->errorMessage = errorMessage;
		this->bRunning = false;

		for (std::function<void()> callback : OnQuitListeners)
			callback();
	}
	WaitCondition.notify_one();
}

void Program::AddThreadToWait(std::thread&& thread)
{
	std::println(std::cout, "Thread {} added to wait list.", thread.native_handle());
	WaitThreads.push_back(std::move(thread));
}

void Program::Wait()
{
	std::unique_lock<std::mutex> lock(WaitMutex);
	if (bRunning) WaitCondition.wait(lock);
	bRunning = false;

	for (std::thread& thread : WaitThreads)
	{
		std::println(std::cout, "Thread {} waiting to join...", thread.native_handle());
		thread.join();
	}

	WaitThreads.clear();
}

void QuitImmediate(int32_t exitCode, std::string_view errorMessage)
{
	Program::Instance.Quit();
	Program::Instance.WaitForQuit();
	std::println(exitCode == 0 ? std::cout : std::cerr, "{}", errorMessage);
	std::exit(exitCode);
}
