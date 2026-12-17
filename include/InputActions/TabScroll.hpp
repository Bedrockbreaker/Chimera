#pragma once

#include <linux/input-event-codes.h>

#include "InputActions/BrowserForwardBack.hpp"
#include "InputSystem/InputAction.hpp"

struct TabScroll : public InputAction
{
private:
	std::shared_ptr<InputBinding> BrowserForwardButton;

public:
	TabScroll(InputBinding& binding, InputBinding& browserForwardButton, IO& input, IPC& ipc)
		: InputAction("TabScroll", binding, input, ipc),
		  BrowserForwardButton(std::shared_ptr<InputBinding>(&browserForwardButton))
	{
	}

	void Initialize() override;

	void Execute() override;

private:
	void OnBrowserForwardDown();

	void OnBrowserForwardUp();
};
