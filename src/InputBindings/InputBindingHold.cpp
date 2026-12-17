#include "InputBindings/InputBindingHold.hpp"

#include "InputBindings/InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"

void InputBindingHold::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	InternalBinding->Process(event, input);
	InputBindingPhase internalPhase = InternalBinding->GetPhase();

	switch (GetPhase())
	{
		case InputBindingPhase::Waiting:
			if (internalPhase == InputBindingPhase::Active)
			{
				TimerHandle =
					Timers->CreateTimer(std::bind(&InputBindingHold::OnTimerEnd, this), ActivationTimeMilliseconds);

				SetPhase(InputBindingPhase::Started);
			}
			break;
		case InputBindingPhase::Started:
			if (internalPhase != InputBindingPhase::Active)
			{
				Timers->CancelTimer(TimerHandle);

				SetPhase(InputBindingPhase::Cancelled);
				SetPhase(InputBindingPhase::Waiting);
			}
			break;
		case InputBindingPhase::Active:
			if (internalPhase != InputBindingPhase::Active)
			{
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
	SetPhase(InputBindingPhase::Active);
}
