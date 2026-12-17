#include "InputBindings/InputBindingRetrigger.hpp"

#include "InputSystem/InputEvent.hpp"
#include "InputSystem/IO.hpp"

void InputBindingRetrigger::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	ChildBinding->Process(event, input);
	InputBindingPhase childPhase = ChildBinding->GetPhase();

	evdev::TypeCode typeCode { evdev::Type { event.type }, evdev::Code { event.code } };

	if (!RetriggeringCodes.contains(typeCode)) return;

	SetPhase(ChildBinding->GetPhase());
}

void InputBindingRetrigger::SetPhase(InputBindingPhase phase)
{
	// Intentially re-perform callbacks

	Phase = phase;
	CallCallbacks(phase);
}
