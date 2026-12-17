#include <limits>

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
#include "InputBindings/InputBindingAll.hpp"
#include "InputBindings/InputBindingButton.hpp"
#include "InputBindings/InputBindingHold.hpp"
#include "InputBindings/InputBindingRetrigger.hpp"
#include "InputBindings/InputBindingShortcut.hpp"
#include "InputSystem/Code.hpp" // DO NOT REMOVE
#include "InputSystem/InputAction.hpp"
#include "InputSystem/InputProcessor.hpp"

int32_t main(int32_t argc, char* argv[])
{
	Scheduler scheduler {};

	InputBindingShortcut exitShortcut {
		{ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_ESC } }
	};
	InputBindingShortcut contextShortcut {
		{ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_DOT } }
	};
	InputBindingShortcut universalCloseShortcut {
		{ evdev::Code { BTN_SIDE }, evdev::Code { BTN_MIDDLE } }
	};
	InputBindingShortcut universalNewShortcut {
		{ evdev::Code { BTN_EXTRA }, evdev::Code { BTN_MIDDLE } }
	};
	InputBindingHold universalNewHold { std::shared_ptr<InputBindingShortcut>(&universalNewShortcut), 250, scheduler };

	InputBindingButton browserBackButton { evdev::Code { BTN_SIDE } };
	InputBindingButton browserForwardButton { evdev::Code { BTN_EXTRA } };

	InputBindingButton scrollWheel {
		evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } },
		 std::numeric_limits<int32_t>::min()
	};
	InputBindingShortcut tabScrollShortcut {
		{ std::shared_ptr<InputBinding>(&browserForwardButton), std::shared_ptr<InputBinding>(&scrollWheel) },
		~KeyBitmask { evdev::Code { BTN_EXTRA } },
		{ evdev::Code { BTN_EXTRA } }
	};
	InputBindingRetrigger tabScrollTrigger { std::shared_ptr<InputBinding>(&tabScrollShortcut),
											 { evdev::TypeCode { evdev::Type::rel, evdev::Code { REL_WHEEL } } } };

	InputBindingButton testButton { evdev::Code { KEY_MICMUTE } };

	Config config {};
	config.Parse(argc, argv);

	IO input = IO::Create(config);

	IPC ipc {};
	ipc.StartServer();

	std::vector<std::unique_ptr<InputAction>> hotkeys {};
	hotkeys.emplace_back(std::make_unique<EmergencyExit>(exitShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<Context>(contextShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalClose>(universalCloseShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalNew>(universalNewHold, input, ipc));
	hotkeys.emplace_back(std::make_unique<TabScroll>(tabScrollTrigger, input, ipc));
	hotkeys.emplace_back(std::make_unique<BrowserForwardBack>(browserForwardButton, browserBackButton, input, ipc));
	hotkeys.emplace_back(std::make_unique<Test>(testButton, input, ipc));

	InputProcessor processor { input };
	processor.Initialize(config, std::move(hotkeys));
	processor.StartReadingInput(InputProcessor::ThreadSpawnBehavior::Detached);

	Program::Instance.WaitForQuit();
	std::pair<int32_t, std::string_view> exit = Program::Instance.GetExit();
	QuitImmediate(exit.first, exit.second);
}
