#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct Test : public InputAction
{
public:
	Test(InputBinding& binding, IO& input, IPC& ipc) : InputAction("Test", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;

private:
	void OnGetHoveredWindow(
		int32_t		cursorX,
		int32_t		cursorY,
		std::string windowId,
		int32_t		windowX,
		int32_t		windowY,
		int32_t		windowWidth,
		int32_t		windowHeight,
		std::string resourceClass);
};
