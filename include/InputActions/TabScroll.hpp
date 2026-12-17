#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct TabScroll : public InputAction
{
public:
	TabScroll(InputBinding& binding, IO& input, IPC& ipc) : InputAction("TabScroll", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;
};
