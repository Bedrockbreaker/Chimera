#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct UniversalClose : public InputAction
{
private:
	bool bCompleted = false;

public:
	UniversalClose(InputBinding& binding, IO& input, IPC& ipc) : InputAction("UniversalClose", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;

private:
	void OnRelease();
};
