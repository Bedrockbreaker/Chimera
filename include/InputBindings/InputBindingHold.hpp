#pragma once

#include <libevdevxx/evdevxx.hpp>

#include "Core/Scheduler.hpp"
#include "InputBindings/InputBinding.hpp"

struct InputBindingHold : public InputBinding
{
protected:
	std::shared_ptr<InputBinding> InternalBinding;

	std::shared_ptr<Scheduler> Timers;

	Scheduler::TimerHandle TimerHandle;

	int32_t ActivationTimeMilliseconds = 0.0f;

public:
	InputBindingHold(std::shared_ptr<InputBinding> binding, int32_t activationTimeMilliseconds, Scheduler& scheduler)
		: InternalBinding(binding),
		  ActivationTimeMilliseconds(activationTimeMilliseconds),
		  Timers(std::shared_ptr<Scheduler>(&scheduler))
	{
	}

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override;

private:
	void OnTimerEnd();
};
