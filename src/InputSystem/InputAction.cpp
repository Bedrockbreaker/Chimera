#include "InputSystem/InputAction.hpp"

#include "InputBindings/InputBinding.hpp"

void InputAction::Process(const InputEvent& event)
{
	Binding->Process(event, Input);
}
