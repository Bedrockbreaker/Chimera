#pragma once

#include <linux/input-event-codes.h>

#include "InputSystem/InputAction.hpp"

struct UniversalNew : public InputAction
{
public:
	UniversalNew(InputBinding& binding, IO& input, IPC& ipc) : InputAction("UniversalNew", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override {}

private:
	void OnHold();

	void OnTap();

	void OnRelease();

	void OnGetActiveWindowForTap(
		int32_t		cursorX,
		int32_t		cursorY,
		std::string windowId,
		int32_t		windowX,
		int32_t		windowY,
		int32_t		windowWidth,
		int32_t		windowHeight,
		std::string resourceClass);

	void OnGetActiveWindowForHold(
		int32_t		cursorX,
		int32_t		cursorY,
		std::string windowId,
		int32_t		windowX,
		int32_t		windowY,
		int32_t		windowWidth,
		int32_t		windowHeight,
		std::string resourceClass);
};
