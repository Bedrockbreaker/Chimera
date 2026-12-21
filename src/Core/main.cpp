#include <linux/input-event-codes.h>

#include "Core/Config.hpp"
#include "Core/IPC.hpp"
#include "Core/Program.hpp"
#include "Core/Scheduler.hpp"
#include "InputActions/BrowserForwardBack.hpp"
#include "InputActions/Context.hpp"
#include "InputActions/EmergencyExit.hpp"
#include "InputActions/TabScroll.hpp"
#include "InputActions/Test.hpp"
#include "InputActions/UniversalClose.hpp"
#include "InputActions/UniversalNew.hpp"
#include "InputBindings/InputBindingAny.hpp"
#include "InputBindings/InputBindingButton.hpp"
#include "InputBindings/InputBindingConstant.hpp"
#include "InputBindings/InputBindingHold.hpp"
#include "InputBindings/InputBindingRetrigger.hpp"
#include "InputBindings/InputBindingShortcut.hpp"
#include "InputSystem/Code.hpp" // DO NOT REMOVE
#include "InputSystem/InputAction.hpp"
#include "InputSystem/InputProcessor.hpp"

int32_t main(int32_t argc, char* argv[])
{
	Scheduler scheduler {};

	InputBindingButton	 escapeButton { evdev::Code { KEY_ESC } };
	InputBindingHold	 exitHold { std::shared_ptr<InputBinding>(&escapeButton), 3000, scheduler };
	InputBindingShortcut contextShortcut {
		{ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_DOT } }
	};
	InputBindingShortcut universalClose1 {
		{ evdev::Code { BTN_SIDE }, evdev::Code { BTN_MIDDLE } }
	};
	InputBindingButton	 universalClose2 { evdev::Code { KEY_F14 } };
	InputBindingAny		 universalClose { std::shared_ptr<InputBindingShortcut>(&universalClose1),
										  std::shared_ptr<InputBindingButton>(&universalClose2) };
	InputBindingShortcut universalNewShortcut1 {
		{ evdev::Code { BTN_EXTRA }, evdev::Code { BTN_MIDDLE } }
	};
	InputBindingButton universalNewShortcut2 { evdev::Code { KEY_F15 } };
	InputBindingAny	   universalNewShortcut { std::shared_ptr<InputBindingShortcut>(&universalNewShortcut1),
											  std::shared_ptr<InputBindingButton>(&universalNewShortcut2) };
	InputBindingHold   universalNewHold { std::shared_ptr<InputBindingAny>(&universalNewShortcut), 250, scheduler };

	InputBindingButton	 browserBackButton { evdev::Code { BTN_SIDE } };
	InputBindingButton	 browserForwardButton { evdev::Code { BTN_EXTRA } };
	InputBindingConstant bindingActive { InputBindingPhase::Active };

	// InputBindingRetrigger tabScrollTrigger1 { std::shared_ptr<InputBinding>(&browserForwardButton),
	// 										  { evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } } } };
	InputBindingRetrigger tabScrollTrigger2 { std::shared_ptr<InputBinding>(&bindingActive),
											  { evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_HWHEEL } } } };
	// InputBindingAny		  tabScrollBase { std::shared_ptr<InputBindingRetrigger>(&tabScrollTrigger1),
	// 									  std::shared_ptr<InputBindingRetrigger>(&tabScrollTrigger2) };
	// InputBindingRetrigger tabScroll {
	// 	std::shared_ptr<InputBindingAny>(&tabScrollBase),
	// 	{ evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } },
	// 												   evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_HWHEEL } }
	// }
	// };

	InputBindingButton testButton { evdev::Code { KEY_MICMUTE } };

	Config config {};
	config.Parse(argc, argv);

	IO input = IO::Create(config);

	IPC ipc {};
	ipc.StartServer();

	std::vector<std::unique_ptr<InputAction>> hotkeys {};
	hotkeys.emplace_back(std::make_unique<EmergencyExit>(exitHold, input, ipc));
	hotkeys.emplace_back(std::make_unique<Context>(contextShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalClose>(universalClose, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalNew>(universalNewHold, input, ipc));
	hotkeys.emplace_back(std::make_unique<TabScroll>(tabScrollTrigger2, browserForwardButton, input, ipc));
	hotkeys.emplace_back(std::make_unique<BrowserForwardBack>(browserForwardButton, browserBackButton, input, ipc));
	hotkeys.emplace_back(std::make_unique<Test>(testButton, input, ipc));

	InputProcessor processor { input };
	processor.Initialize(config, std::move(hotkeys));
	processor.StartReadingInput(InputProcessor::ThreadSpawnBehavior::Detached);

	Program::Instance.WaitForQuit();
	std::pair<int32_t, std::string_view> exit = Program::Instance.GetExit();
	QuitImmediate(exit.first, exit.second);
}
