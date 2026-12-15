#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct Test : public InputAction
{
public:
	Test(InputBinding& binding, IO& input, IPC& ipc) : InputAction("Test", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;
};
