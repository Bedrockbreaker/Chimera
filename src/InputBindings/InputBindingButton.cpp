#include "InputBindings/InputBindingButton.hpp"

#include "InputSystem/InputEvent.hpp"

void InputBindingButton::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	if (event.type != TypeCode.type || event.code != TypeCode.code) return;

	bool bPrevPressed = bPressed;
	bPressed = event.value > Threshold;

	if (bPressed == bPrevPressed) return;

	if (bPressed)
	{
		SetPhase(InputBindingPhase::Active);
	}
	else
	{
		SetPhase(InputBindingPhase::Completed);
		SetPhase(InputBindingPhase::Waiting);
	}
}
