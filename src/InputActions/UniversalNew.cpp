#include "InputActions/UniversalNew.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <sigc++/functors/mem_fun.h>

#include "InputActions/BrowserForwardBack.hpp"
#include "InputBindings/InputBinding.hpp"

void UniversalNew::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&UniversalNew::OnHold, this));
	Binding->AddCallback(InputBindingPhase::Cancelled, std::bind(&UniversalNew::OnTap, this));

	Binding->AddCallback(InputBindingPhase::Waiting, std::bind(&UniversalNew::OnRelease, this));
}

void UniversalNew::OnHold()
{
	BrowserForwardBack::bBrowserForwardConsumed = true;
	Comms->GetScriptRunner().ActivateAndGetHoveredWindow(sigc::mem_fun(*this, &UniversalNew::OnGetActiveWindowForHold));
}

void UniversalNew::OnTap()
{
	BrowserForwardBack::bBrowserForwardConsumed = true;
	Comms->GetScriptRunner().ActivateAndGetHoveredWindow(sigc::mem_fun(*this, &UniversalNew::OnGetActiveWindowForTap));
}

void UniversalNew::OnRelease()
{
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_EXTRA }, true);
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
		Input->WriteKeyUpDown(evdev::Code { KEY_REFRESH });
		Input->FlushOutput();
	}
	else if (resourceClass == "org.kde.dolphin")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_N } });
		Input->FlushOutput();
	}
	else if (resourceClass.empty())
	{
		Comms->LaunchProcess("xdg-open", { std::getenv("HOME") });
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
