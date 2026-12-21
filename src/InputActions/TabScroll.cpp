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
	// BrowserForwardButton->AddCallback(InputBindingPhase::Active, std::bind(&TabScroll::OnBrowserForwardDown, this));
	// BrowserForwardButton->AddCallback(InputBindingPhase::Completed, std::bind(&TabScroll::OnBrowserForwardUp, this));

	Input->SetSuppressPhysicalCode(evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_HWHEEL } }, true);
	Input->SetSuppressPhysicalCode(evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_HWHEEL_HI_RES } }, true);
}

void TabScroll::Execute()
{
	ASSERT(Input != nullptr);

	// int32_t scrollAmount =
	// 	-Input->GetAggregatedPhysicalState().GetCode(evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } });

	// if (scrollAmount != 0)
	// {
	// 	BrowserForwardBack::bBrowserForwardConsumed = true;
	// }
	// else
	// {
	int32_t scrollAmount =
		Input->GetAggregatedPhysicalState().GetCode(evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_HWHEEL } });
	// }

	if (scrollAmount < 0) Input->Write(evdev::Code { KEY_LEFTSHIFT }, true);
	Input->WriteChord({ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_TAB } });
	if (scrollAmount < 0) Input->Write(evdev::Code { KEY_LEFTSHIFT }, false);

	Input->FlushOutput();
}

void TabScroll::OnBrowserForwardDown()
{
	Input->SetSuppressPhysicalCode(
		TypeCodeMask {
			evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL }		  },
			evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL_HI_RES } }
	   },
		true);
}

void TabScroll::OnBrowserForwardUp()
{
	Input->SetSuppressPhysicalCode(
		TypeCodeMask {
			evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL }		  },
			evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL_HI_RES } }
	   },
		false);
}
