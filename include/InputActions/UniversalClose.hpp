#pragma once

#include <linux/input-event-codes.h>
#include <regex>

#include "InputSystem/InputAction.hpp"

struct UniversalClose : public InputAction
{
private:
	inline const static std::regex CtrlWApplications { "^(brave-browser|com.microsoft.VSCode)$" };

	inline constexpr static int32_t BROWSER_TAB_HEIGHT = 40;

	inline constexpr static int32_t VSCODE_TAB_HEIGHT_MAX = 64;

	inline constexpr static int32_t VSCODE_TAB_HEIGHT_MIN = 32;

public:
	UniversalClose(InputBinding& binding, IO& input, IPC& ipc) : InputAction("UniversalClose", binding, input, ipc) {}

	void Initialize() override;

	void Execute() override;

private:
	void OnRelease();

	void OnGetActiveWindow(
		int32_t		cursorX,
		int32_t		cursorY,
		std::string windowId,
		int32_t		windowX,
		int32_t		windowY,
		int32_t		windowWidth,
		int32_t		windowHeight,
		std::string resourceClass);
};
