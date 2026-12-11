#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

class EmergencyExit : public InputAction
{
public:
	constexpr EmergencyExit(InputBinding& binding, IO& input) : InputAction("Emergency Exit", binding, input) {}

	void Initialize() override;

	void Execute() override;
};
