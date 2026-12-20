#include "Core/Scheduler.hpp"
#include "Core/Program.hpp"
#include <chrono>

Scheduler::Scheduler()
{
	Program::Instance.AddThreadToWait(std::thread(&Scheduler::StartManagingTimers, this));
	Program::Instance.AddOnQuitListener([this]() { this->TimerThreadNotifier.notify_one(); });
}

template <typename Int64T>
	requires std::is_same_v<int64_t, Int64T>
Scheduler::TimerHandle
	Scheduler::CreateTimer(std::function<void()> callback, Int64T unixEpochTimestamp, bool bRepeating)
{
	int32_t newTimerId;

	{
		std::unique_lock<std::mutex> lock { ThreadMutex };

		newTimerId = NewTimerId++;

		Timers.emplace_back(newTimerId, callback, unixEpochTimestamp, bRepeating);
		std::sort(Timers.begin(), Timers.end(), [](Timer& a, Timer& b) { return b < a; });
	}

	TimerThreadNotifier.notify_one();

	return TimerHandle { newTimerId };
}

template Scheduler::TimerHandle
	Scheduler::CreateTimer(std::function<void()> callback, int64_t unixEpochTimestamp, bool bRepeating);

void Scheduler::SetTimerRepeating(TimerHandle handle, bool bRepeating)
{
	std::unique_lock<std::mutex> lock { ThreadMutex };

	for (Timer& timer : Timers)
	{
		if (timer.Id == handle.TimerId)
		{
			timer.SetRepeating(bRepeating);
			break;
		}
	}
}

void Scheduler::CancelTimer(TimerHandle handle)
{
	std::unique_lock<std::mutex> lock { ThreadMutex };

	for (Timer& timer : Timers)
	{
		if (timer.Id == handle.TimerId)
		{
			timer.Clear();
			break;
		}
	}
}

void Scheduler::StartManagingTimers()
{
	while (Program::Instance.IsRunning())
	{
		std::unique_lock<std::mutex> lock { ThreadMutex };

		while (Timers.empty() && Program::Instance.IsRunning())
			TimerThreadNotifier.wait(lock);

		if (!Program::Instance.IsRunning()) break;

		int64_t now = GetEpochMillisecondsNow();
		int64_t deadline = Timers.back().Timestamp;

		if (now < deadline)
		{
			TimerThreadNotifier.wait_for(lock, std::chrono::duration<int64_t, std::milli>(deadline - now));
		}
		else
		{
			// TODO: repeating timers
			Timer timer = std::move(Timers.back());
			Timers.pop_back();

			lock.unlock();
			timer.Execute();
		}
	}
}
