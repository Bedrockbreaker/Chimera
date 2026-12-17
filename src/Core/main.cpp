#include "Core/Config.hpp"
#include "Core/IPC.hpp"
#include "Core/Program.hpp"
#include "Core/Scheduler.hpp"
#include "InputActions/Context.hpp"
#include "InputActions/EmergencyExit.hpp"
#include "InputActions/Test.hpp"
#include "InputActions/UniversalClose.hpp"
#include "InputActions/UniversalNew.hpp"
#include "InputBindings/InputBindingButton.hpp"
#include "InputBindings/InputBindingHold.hpp"
#include "InputBindings/InputBindingShortcut.hpp"
#include "InputSystem/Code.hpp" // DO NOT REMOVE
#include "InputSystem/InputAction.hpp"
#include "InputSystem/InputProcessor.hpp"
#include <linux/input-event-codes.h>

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
	InputBindingButton testButton { evdev::Code { KEY_MICMUTE } };

	Config config {};
	config.Parse(argc, argv);

	IO input = IO::Create(config);

	IPC ipc {};
	ipc.StartServer();

	std::vector<std::unique_ptr<InputAction>> hotkeys {};
	hotkeys.emplace_back(std::make_unique<EmergencyExit>(exitShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<Context>(contextShortcut, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalClose>(universalCloseShortcut, browserBackButton, input, ipc));
	hotkeys.emplace_back(std::make_unique<UniversalNew>(universalNewHold, browserForwardButton, input, ipc));
	hotkeys.emplace_back(std::make_unique<Test>(testButton, input, ipc));

	InputProcessor processor { input };
	processor.Initialize(config, std::move(hotkeys));
	processor.StartReadingInput(InputProcessor::ThreadSpawnBehavior::Detached);

	Program::Instance.WaitForQuit();
	std::pair<int32_t, std::string_view> exit = Program::Instance.GetExit();
	QuitImmediate(exit.first, exit.second);
}
