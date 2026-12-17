#include "InputActions/BrowserForwardBack.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <sigc++/functors/mem_fun.h>

#include "InputBindings/InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"

void BrowserForwardBack::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Waiting, std::bind(&BrowserForwardBack::OnBrowserForwardReleased, this));
	BackBinding->AddCallback(InputBindingPhase::Waiting, std::bind(&BrowserForwardBack::OnBrowserBackReleased, this));

	Input->SetSuppressPhysicalKey(evdev::Code { BTN_EXTRA }, true);
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);
}

void BrowserForwardBack::Process(const InputEvent& event)
{
	InputAction::Process(event);
	BackBinding->Process(event, Input);
}

void BrowserForwardBack::OnBrowserForwardReleased()
{
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_EXTRA }, true);

	if (!bBrowserForwardConsumed)
	{
		// Cannot use WriteKeyUpDown, since applications need the events to be separated.
		Input->Write(evdev::Code { BTN_EXTRA }, true);
		Input->FlushOutput();
		Input->Write(evdev::Code { BTN_EXTRA }, false);
		Input->FlushOutput();
	}

	bBrowserForwardConsumed = false;
}

void BrowserForwardBack::OnBrowserBackReleased()
{
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);

	if (!bBrowserBackConsumed)
	{
		// Cannot use WriteKeyUpDown, since applications need the events to be separated.
		Input->Write(evdev::Code { BTN_SIDE }, true);
		Input->FlushOutput();
		Input->Write(evdev::Code { BTN_SIDE }, false);
		Input->FlushOutput();
	}

	bBrowserBackConsumed = false;
}
