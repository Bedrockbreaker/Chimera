#include "Config.hpp"
#include "InputActions/EmergencyExit.hpp"
#include "InputActions/Test.hpp"
#include "InputBindings/InputBindingButton.hpp"
#include "InputBindings/InputBindingShortcut.hpp"
#include "InputSystem/Code.hpp" // DO NOT REMOVE
#include "InputSystem/InputAction.hpp"
#include "InputSystem/InputProcessor.hpp"
#include "IPC.hpp"
#include "Program.hpp"

int32_t main(int32_t argc, char* argv[])
{
	InputBindingShortcut exitShortcut {
		{ evdev::Code { KEY_LEFTCTRL }, evdev::Code { KEY_ESC } }
	};

	InputBindingButton testButton { evdev::Code { KEY_G } };

	Config config {};
	config.Parse(argc, argv);

	IO input = IO::Create(config);

	std::vector<std::unique_ptr<InputAction>> hotkeys {};
	hotkeys.emplace_back(std::make_unique<EmergencyExit>(exitShortcut, input));
	hotkeys.emplace_back(std::make_unique<Test>(testButton, input));

	InputProcessor processor { input };
	processor.Initialize(config, std::move(hotkeys));
	processor.StartReadingInput(InputProcessor::ThreadSpawnBehavior::Detached);

	IPC ipc {};
	ipc.StartServer();

	Program::Instance.WaitForQuit();
	std::pair<int32_t, std::string_view> exit = Program::Instance.GetExit();
	QuitImmediate(exit.first, exit.second);
}
