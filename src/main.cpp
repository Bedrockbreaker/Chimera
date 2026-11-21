#include <iostream>
#include <print>

#include "ChimeraIn.hpp"
#include "Config.hpp"
#include "Hotkey.hpp"
#include "Hotkeys/EmergencyExit.hpp"
#include "Hotkeys/Test.hpp"
#include "Program.hpp"

int32_t main(int32_t argc, char* argv[])
{
	Config							config;
	std::pair<int32_t, std::string> result = config.Parse(argc, argv);

	if (!result.second.empty())
	{
		std::println(result.first == 0 ? std::cout : std::cerr, "{}", result.second);
		return result.first;
	}

	std::vector<std::unique_ptr<Hotkey>> hotkeys {};
	hotkeys.emplace_back(std::make_unique<EmergencyExit>(EmergencyExit {}));
	hotkeys.emplace_back(std::make_unique<Test>(Test {}));

	ChimeraIn input;
	input.Initialize(config, std::move(hotkeys));
	std::pair<int32_t, std::string> inputResult = input.StartReadingInput(ChimeraIn::ThreadSpawnBehavior::Detached);

	if (!inputResult.second.empty())
	{
		std::println(inputResult.first == 0 ? std::cout : std::cerr, "{}", inputResult.second);
		return inputResult.first;
	}

	Program::Instance.WaitForQuit();
	std::pair<int32_t, std::string> exitResult = Program::Instance.GetExit();
	std::println(exitResult.first == 0 ? std::cout : std::cerr, "{}", exitResult.second);
	return exitResult.first;
}
