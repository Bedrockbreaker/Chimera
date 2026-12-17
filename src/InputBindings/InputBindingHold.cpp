#include "InputBindings/InputBindingHold.hpp"

#include "InputBindings/InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"
#include <iostream>

void InputBindingHold::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	InternalBinding->Process(event, input);
	InputBindingPhase internalPhase = InternalBinding->GetPhase();

	switch (GetPhase())
	{
		case InputBindingPhase::Waiting:
			if (internalPhase == InputBindingPhase::Active)
			{
				std::println(std::cout, "Hold Waiting -> Started");

				TimerHandle =
					Timers->CreateTimer(std::bind(&InputBindingHold::OnTimerEnd, this), ActivationTimeMilliseconds);

				SetPhase(InputBindingPhase::Started);
			}
			break;
		case InputBindingPhase::Started:
			if (internalPhase != InputBindingPhase::Active)
			{
				std::println(std::cout, "Hold Started -> Cancelled -> Waiting");

				Timers->CancelTimer(TimerHandle);

				SetPhase(InputBindingPhase::Cancelled);
				SetPhase(InputBindingPhase::Waiting);
			}
			break;
		case InputBindingPhase::Active:
			if (internalPhase != InputBindingPhase::Active)
			{
				std::println(std::cout, "Hold Started Active -> Completed -> Waiting");
				SetPhase(InputBindingPhase::Completed);
				SetPhase(InputBindingPhase::Waiting);
			}
			break;
		case InputBindingPhase::Completed:
		case InputBindingPhase::Cancelled:
		case InputBindingPhase::LastEnum:
			// Should never happen
			break;
	}
}

void InputBindingHold::OnTimerEnd()
{
	std::println(std::cout, "Hold (timer end) -> Active");
	SetPhase(InputBindingPhase::Active);
}
