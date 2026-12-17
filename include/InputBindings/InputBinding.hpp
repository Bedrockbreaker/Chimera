#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

class InputProcessor;
class IO;
struct InputEvent;

enum class InputBindingPhase : uint8_t
{
	Waiting,

	Started,

	Active,

	Completed,

	Cancelled,

	LastEnum
};

struct InputBinding
{
protected:
	std::array<std::vector<std::function<void()>>, static_cast<uint8_t>(InputBindingPhase::LastEnum)> Callbacks {};

	InputBindingPhase Phase = InputBindingPhase::Waiting;

public:
	InputBinding() {}

	virtual ~InputBinding() = default;

	virtual InputBindingPhase GetPhase() { return Phase; }

	virtual void Process(const InputEvent& event, std::shared_ptr<IO> input) = 0;

	virtual void AddCallback(InputBindingPhase phase, std::function<void()> callback)
	{
		Callbacks[static_cast<uint8_t>(phase)].push_back(callback);
	}

protected:
	virtual void SetPhase(InputBindingPhase phase)
	{
		if (Phase != phase)
		{
			Phase = phase;
			CallCallbacks(phase);
		}
	}

	virtual void CallCallbacks(InputBindingPhase phase)
	{
		for (std::function<void()>& callback : Callbacks[static_cast<uint8_t>(phase)])
			callback();
	}
};
