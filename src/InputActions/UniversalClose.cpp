#include "InputActions/UniversalClose.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <regex>
#include <sigc++/functors/mem_fun.h>

#include "InputBindings/InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"

void UniversalClose::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&UniversalClose::Execute, this));
	Binding->AddCallback(InputBindingPhase::Completed, std::bind(&UniversalClose::OnCompleted, this));

	BrowserBackBinding->AddCallback(
		InputBindingPhase::Completed, std::bind(&UniversalClose::OnBrowserBackReleased, this));

	Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);
}

void UniversalClose::Process(const InputEvent& event)
{
	InputAction::Process(event);
	BrowserBackBinding->Process(event, Input);
}

void UniversalClose::Execute()
{
	ASSERT(Comms != nullptr);

	bCompleted = true;
	Comms->GetScriptRunner().ActivateAndGetHoveredWindow(sigc::mem_fun(*this, &UniversalClose::OnGetActiveWindow));
}

void UniversalClose::OnCompleted()
{
	// The shortcut binding un-suppresses the BTN_SIDE key, so we need to re-suppress it here.
	Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);
}

void UniversalClose::OnBrowserBackReleased()
{
	if (!bCompleted)
	{
		// Cannot use WriteKeyUpDown, since applications need the events to be separated.
		Input->Write(evdev::Code { BTN_SIDE }, true);
		Input->FlushOutput();
		Input->Write(evdev::Code { BTN_SIDE }, false);
		Input->FlushOutput();
	}

	bCompleted = false;
}

void UniversalClose::OnGetActiveWindow(
	int32_t		cursorX,
	int32_t		cursorY,
	std::string windowId,
	int32_t		windowX,
	int32_t		windowY,
	int32_t		windowWidth,
	int32_t		windowHeight,
	std::string resourceClass)
{
	if (std::regex_match(resourceClass, CtrlWApplications))
	{
		ASSERT(Input != nullptr);

		// TODO: if brave/vscode, close hovered tab (based on relative mouse location)

		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_W } });
		Input->FlushOutput();
	}
	else if (resourceClass == "org.kde.konsole")
	{
		Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_LEFTSHIFT }, evdev::Code { KEY_W } });
		Input->FlushOutput();
	}
	else
	{
		ASSERT(Comms != nullptr);

		Comms->GetScriptRunner().CloseActiveWindow();
	}
}
