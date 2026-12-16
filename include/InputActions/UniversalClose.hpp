#pragma once

#include <linux/input-event-codes.h>
#include <regex>

#include "InputSystem/InputAction.hpp"

struct UniversalClose : public InputAction
{
private:
	inline static std::regex CtrlWApplications { "^(brave-browser|com.microsoft.VSCode)$" };

	bool bCompleted = false;

	std::shared_ptr<InputBinding> BrowserBackBinding;

public:
	UniversalClose(InputBinding& mainBinding, InputBinding& browserBackBinding, IO& input, IPC& ipc)
		: InputAction("UniversalClose", mainBinding, input, ipc),
		  BrowserBackBinding(std::shared_ptr<InputBinding>(&browserBackBinding))
	{
	}

	void Initialize() override;

	void Process(const InputEvent& event) override;

	void Execute() override;

private:
	void OnCompleted();

	void OnBrowserBackReleased();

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
