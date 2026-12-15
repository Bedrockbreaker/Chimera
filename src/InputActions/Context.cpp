#include "InputActions/Context.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>

#include "InputBindings/InputBinding.hpp"

void Context::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&Context::Execute, this));
}

void Context::Execute()
{
	ASSERT(Input != nullptr);

	Comms->GetScriptRunner().GetActiveWindow([this](
												 int32_t	 cursorX,
												 int32_t	 cursorY,
												 std::string windowId,
												 int32_t	 windowX,
												 int32_t	 windowY,
												 int32_t	 windowWidth,
												 int32_t	 windowHeight,
												 std::string resourceClass) {
		// std::println(
		// 	std::cout,
		// 	"RECEIVED\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}",
		// 	cursorX,
		// 	cursorY,
		// 	windowId,
		// 	windowX,
		// 	windowY,
		// 	windowWidth,
		// 	windowHeight,
		// 	resourceClass);

		if (resourceClass == "com.microsoft.VSCode")
			Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_DOT } });
		else
			Input->WriteKeyUpDown(evdev::Code { KEY_COMPOSE });
		Input->FlushOutput();
	});
}

void Context::CallbackReceived(int32_t foo, int32_t bar) {}
