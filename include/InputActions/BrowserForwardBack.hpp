#pragma once

#include "InputSystem/InputAction.hpp"

class BrowserForwardBack : public InputAction
{
public:
	inline static bool bBrowserForwardConsumed = false;

	inline static bool bBrowserBackConsumed = false;

private:
	std::shared_ptr<InputBinding> ForwardBinding;

	std::shared_ptr<InputBinding> BackBinding;

public:
	BrowserForwardBack(InputBinding& forwardBinding, InputBinding& backBinding, IO& input, IPC& ipc)
		: InputAction("BrowserForwardBack", forwardBinding, input, ipc),
		  BackBinding(std::shared_ptr<InputBinding>(&backBinding))
	{
	}

	void Initialize() override;

	void Process(const InputEvent& event) override;

	void Execute() override {};

private:
	void OnBrowserForwardReleased();

	void OnBrowserBackReleased();
};
