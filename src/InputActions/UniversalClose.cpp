#include "InputActions/UniversalClose.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>

#include "InputBindings/InputBinding.hpp"

void UniversalClose::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&UniversalClose::Execute, this));
	Binding->AddCallback(InputBindingPhase::Completed, std::bind(&UniversalClose::OnRelease, this));
	Binding->AddCallback(InputBindingPhase::Cancelled, std::bind(&UniversalClose::OnRelease, this));

	Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);
}

void UniversalClose::Execute()
{
	ASSERT(Input != nullptr);
	bCompleted = true;

	Comms->GetScriptRunner().ActivateAndGetHoveredWindow([this](
															 int32_t	 cursorX,
															 int32_t	 cursorY,
															 std::string windowId,
															 int32_t	 windowX,
															 int32_t	 windowY,
															 int32_t	 windowWidth,
															 int32_t	 windowHeight,
															 std::string resourceClass) {
		std::println(
			std::cout,
			"RECEIVED\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}",
			cursorX,
			cursorY,
			windowId,
			windowX,
			windowY,
			windowWidth,
			windowHeight,
			resourceClass);

		if (resourceClass == "brave-browser")
		{
			Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_W } });
			Input->FlushOutput();
		}
		else
		{
			Comms->GetScriptRunner().CloseActiveWindow();
		}
	});
}

void UniversalClose::OnRelease()
{
	if (!bCompleted)
	{
		// Cannot use WriteKeyUpDown, since applications need the events to be separated.
		Input->Write(evdev::Code { BTN_SIDE }, true);
		Input->FlushOutput();
		Input->Write(evdev::Code { BTN_SIDE }, false);
		Input->FlushOutput();
	}
	else
	{
		Input->SetSuppressPhysicalKey(evdev::Code { BTN_SIDE }, true);
	}

	bCompleted = false;
}
