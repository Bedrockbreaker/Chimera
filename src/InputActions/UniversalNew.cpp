#include "InputActions/UniversalNew.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <sigc++/functors/mem_fun.h>

#include "InputBindings/InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"

void UniversalNew::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&UniversalNew::OnHold, this));
	Binding->AddCallback(InputBindingPhase::Cancelled, std::bind(&UniversalNew::OnTap, this));
	Binding->AddCallback(InputBindingPhase::Waiting, std::bind(&UniversalNew::OnReleased, this));

	BrowserForwardBinding->AddCallback(
		InputBindingPhase::Completed, std::bind(&UniversalNew::OnBrowserForwardReleased, this));

	Input->SetSuppressPhysicalKey(evdev::Code { BTN_EXTRA }, true);
}

void UniversalNew::Process(const InputEvent& event)
{
	InputAction::Process(event);
	BrowserForwardBinding->Process(event, Input);
}

void UniversalNew::Execute()
{
	ASSERT(Comms != nullptr);
}

void UniversalNew::OnHold()
{
	bCompleted = true;
	Comms->GetScriptRunner().ActivateAndGetHoveredWindow(sigc::mem_fun(*this, &UniversalNew::OnGetActiveWindowForHold));
}

void UniversalNew::OnTap()
{
	bCompleted = true;
	Comms->GetScriptRunner().ActivateAndGetHoveredWindow(sigc::mem_fun(*this, &UniversalNew::OnGetActiveWindowForTap));
}

void UniversalNew::OnReleased()
{
	// The shortcut binding un-suppresses the BTN_EXTRA key, so we need to re-suppress it here.
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_EXTRA }, true);
}

void UniversalNew::OnBrowserForwardReleased()
{
	if (!bCompleted)
	{
		// Cannot use WriteKeyUpDown, since applications need the events to be separated.
		Input->Write(evdev::Code { BTN_EXTRA }, true);
		Input->FlushOutput();
		Input->Write(evdev::Code { BTN_EXTRA }, false);
		Input->FlushOutput();
	}

	bCompleted = false;
}

void UniversalNew::OnGetActiveWindowForHold(
	int32_t		cursorX,
	int32_t		cursorY,
	std::string windowId,
	int32_t		windowX,
	int32_t		windowY,
	int32_t		windowWidth,
	int32_t		windowHeight,
	std::string resourceClass)
{
	ASSERT(Input != nullptr);
	ASSERT(Comms != nullptr);

	if (resourceClass == "brave-browser")
	{
		Input->WriteKeyUpDown(evdev::Code { KEY_F5 });
		Input->FlushOutput();
	}
	else if (resourceClass == "org.kde.dolphin")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_N } });
		Input->FlushOutput();
	}
	else if (resourceClass == "")
	{
		// TODO: Launch dolphin
	}
}

void UniversalNew::OnGetActiveWindowForTap(
	int32_t		cursorX,
	int32_t		cursorY,
	std::string windowId,
	int32_t		windowX,
	int32_t		windowY,
	int32_t		windowWidth,
	int32_t		windowHeight,
	std::string resourceClass)
{
	ASSERT(Input != nullptr);
	ASSERT(Comms != nullptr);

	if (resourceClass == "brave-browser")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_T } });
		Input->FlushOutput();
	}
	else if (resourceClass == "com.microsoft.VSCode")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_N } });
		Input->FlushOutput();
	}
	else if (resourceClass == "org.kde.dolphin")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTALT }, evdev::Code { KEY_UP } });
		Input->FlushOutput();
	}
	else if (resourceClass == "org.kde.konsole")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_LEFTSHIFT }, evdev::Code { KEY_T } });
		Input->FlushOutput();
	}
}
