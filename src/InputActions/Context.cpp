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

	Comms->GetScriptRunner().GetHoveredWinow(
		[this](int32_t foo, int32_t bar) { std::println(std::cout, "({}, {})", foo, bar); });

	// Input->WriteKeyUpDown(evdev::Code { KEY_COMPOSE });
	// Input->FlushOutput();
}

void Context::CallbackReceived(int32_t foo, int32_t bar) {}
