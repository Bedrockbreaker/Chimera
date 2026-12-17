#pragma once

#include <linux/input-event-codes.h>
#include <regex>

#include "InputSystem/InputAction.hpp"

struct UniversalNew : public InputAction
{
private:
	bool bCompleted = false;

	std::shared_ptr<InputBinding> BrowserForwardBinding;

public:
	UniversalNew(InputBinding& mainBinding, InputBinding& browserForwardBinding, IO& input, IPC& ipc)
		: InputAction("UniversalNew", mainBinding, input, ipc),
		  BrowserForwardBinding(std::shared_ptr<InputBinding>(&browserForwardBinding))
	{
	}

	void Initialize() override;

	void Process(const InputEvent& event) override;

	void Execute() override;

private:
	void OnHold();

	void OnTap();

	void OnReleased();

	void OnBrowserForwardReleased();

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
