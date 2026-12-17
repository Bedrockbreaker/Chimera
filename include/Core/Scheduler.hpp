#pragma once

#include <chrono>
#include <compare>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>

class Scheduler
{
public:
	struct TimerHandle
	{
	private:
		int32_t TimerId = -1;

		friend Scheduler;

	public:
		TimerHandle() = default;

	private:
		TimerHandle(int32_t timerId) : TimerId(timerId) {}
	};

private:
	struct Timer
	{
	public:
		std::function<void()> Callback;

		int64_t Timestamp;

		int32_t Id;

		bool bCleared = false;

		bool bRepeating = false;

	public:
		Timer(int32_t id, std::function<void()> callback, int64_t unixEpochTimestamp, bool bDoRepeat)
			: Callback(callback),
			  Timestamp(unixEpochTimestamp),
			  Id(id),
			  bRepeating(bDoRepeat)
		{
		}

		Timer(Timer&& other) = default;

		Timer& operator=(Timer&& other) = default;

		Timer(Timer& other) = delete;

		Timer& operator=(Timer& other) = delete;

		void SetRepeating(bool bDoRepeat) { bRepeating = bDoRepeat; }

		void Clear() { bCleared = true; }

		void Execute()
		{
			if (!bCleared) Callback();
		}

		friend std::strong_ordering operator<=>(Timer& lhs, Timer& rhs) { return lhs.Timestamp <=> rhs.Timestamp; }
	};

	std::mutex ThreadMutex;

	std::condition_variable TimerThreadNotifier;

	std::vector<Timer> Timers {};

	int32_t NewTimerId = 0;

public:
	Scheduler();

	template <typename Int64T>
		requires std::is_same_v<int64_t, Int64T>
	TimerHandle CreateTimer(std::function<void()> callback, Int64T unixEpochTimestamp, bool bRepeating = false);

	template <typename Int32T>
		requires std::is_same_v<int32_t, Int32T>
	TimerHandle CreateTimer(std::function<void()> callback, Int32T millisecondsFromNow, bool bRepeating = false)
	{
		int64_t timestamp = GetEpochMillisecondsNow() + static_cast<int64_t>(millisecondsFromNow);
		return CreateTimer(callback, timestamp, bRepeating);
	}

	void SetTimerRepeating(TimerHandle handle, bool bRepeating);

	void CancelTimer(TimerHandle handle);

private:
	void StartManagingTimers();

	int64_t GetEpochMillisecondsNow()
	{
		return std::chrono::duration_cast<std::chrono::milliseconds>(
				   std::chrono::high_resolution_clock::now().time_since_epoch())
			.count();
	}
};
