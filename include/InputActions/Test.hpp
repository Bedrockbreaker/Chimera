#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct Test : public InputAction
{
public:
	Test(InputBinding& binding, IO& input) : InputAction("Test", binding, input) {}

	void Initialize() override;

	void Execute() override;
};
