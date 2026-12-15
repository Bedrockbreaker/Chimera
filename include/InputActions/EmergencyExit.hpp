#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

class EmergencyExit : public InputAction
{
public:
	constexpr EmergencyExit(InputBinding& binding, IO& input, IPC& ipc)
		: InputAction("Emergency Exit", binding, input, ipc)
	{
	}

	void Initialize() override;

	void Execute() override;
};
