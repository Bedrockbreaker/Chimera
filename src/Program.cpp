#include "Program.hpp"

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
	WaitThread.join();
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
	}
	WaitCondition.notify_one();
}

void Program::AddThreadToWait(std::thread&& thread)
{
	WaitThreads.push_back(std::move(thread));
}

void Program::Wait()
{
	std::unique_lock<std::mutex> lock(WaitMutex);
	WaitCondition.wait(lock);
	bRunning = false;

	for (std::thread& thread : WaitThreads)
		thread.join();

	WaitThreads.clear();
}
