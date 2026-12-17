#pragma once

#include <libevdevxx/evdevxx.hpp>
#include <unordered_set>

#include "InputBinding.hpp"
#include "InputSystem/Code.hpp" // DO NOT DELETE

struct InputBindingRetrigger : public InputBinding
{
protected:
	std::shared_ptr<InputBinding> ChildBinding;

	std::unordered_set<evdev::TypeCode> RetriggeringCodes;

public:
	InputBindingRetrigger(
		std::shared_ptr<InputBinding> childBinding, const std::unordered_set<evdev::TypeCode>& retriggeringCodes)
		: ChildBinding(childBinding),
		  RetriggeringCodes(retriggeringCodes)
	{
	}

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override;

	void SetPhase(InputBindingPhase phase) override;
};
