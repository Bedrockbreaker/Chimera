#include "InputActions/TabScroll.hpp"

#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <sigc++/functors/mem_fun.h>

#include "InputActions/BrowserForwardBack.hpp"
#include "InputBindings/InputBinding.hpp"

void TabScroll::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&TabScroll::Execute, this));
}

void TabScroll::Execute()
{
	ASSERT(Input != nullptr);

	BrowserForwardBack::bBrowserForwardConsumed = true;

	int32_t scrollAmount =
		Input->GetAggregatedPhysicalState().GetCode(evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } });

	if (scrollAmount > 0) Input->Write(evdev::Code { KEY_LEFTSHIFT }, true);
	Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_TAB } });
	if (scrollAmount > 0) Input->Write(evdev::Code { KEY_LEFTSHIFT }, false);

	Input->FlushOutput();
}
