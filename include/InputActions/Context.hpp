#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct Context : public InputAction
{
public:
	Context(InputBinding& binding, IO& input, IPC& ipc) : InputAction("Context", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;

private:
	void CallbackReceived(int32_t foo, int32_t bar);
};
