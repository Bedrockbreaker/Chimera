#include "Core/Config.hpp"

#include <format>
#include <fstream>
#include <string>
#include <unordered_map>

#include "Core/Chimera.hpp"
#include "Core/Program.hpp"

constexpr std::string GetHelp(std::string_view programName)
{
	return std::format(
		"Usage: {} [-c|--config <path>] [-d|--device <device_name>...]"
		R"(

If command line arguments are specified, they override config file values.

Options:
	-c, --config <path>           Path to config file. Default location is ~/.config/chimera/config.ini.
	-d, --device <device_name>    Name of device to grab input from. Specify multiple times for multiple devices.
	-v, --version                 Print version and exit.
	-h, --help                    Print help and exit.)",
		programName);
}

void Config::Parse(int32_t argc, char* argv[])
{
	for (int32_t i = 1; i < argc; i++)
	{
		std::string_view arg { argv[i] };

		if (arg == "--config" || arg == "-c")
		{
			if (!ConfigPath.empty()) QuitImmediate(1, "Multiple config paths specified, only one allowed.");
			if (i == argc - 1) QuitImmediate(1, "No config path specified.");

			ConfigPath = argv[++i];
		}
		else if (arg == "--device" || arg == "-d")
		{
			if (i == argc - 1) QuitImmediate(1, "No device name specified.");

			DeviceNames.emplace_back(argv[++i]);
		}
		else if (arg == "--version" || arg == "-v")
		{
			QuitImmediate(0, CHIMERA_VERSION);
		}
		else if (arg == "--help" || arg == "-h")
		{
			QuitImmediate(0, GetHelp(argv[0]));
		}
		else
		{
			QuitImmediate(1, std::format("Unknown argument: {}", arg));
		}
	}

	if (ConfigPath.empty())
	{
		std::string configHome;

		char* envConfigHome = std::getenv("XDG_CONFIG_HOME");
		if (envConfigHome)
		{
			configHome = envConfigHome;
		}
		else
		{
			char* home = std::getenv("HOME");
			if (home)
			{
				configHome = std::format("{}/.config", home);
			}
			else
			{
				configHome = ".";
			}
		}

		ConfigPath = std::format("{}/chimera/config.ini", configHome);

		CreateConfigIfMissing();
	}

	Reload();

	if (DeviceNames.empty()) QuitImmediate(1, "No device names specified.");
	if (VirtualDeviceName.empty()) VirtualDeviceName = "Chimera Virtual Device";
}

void Config::ApplyConfig(const std::filesystem::path& path)
{
	ConfigPath = path;
	Reload();
}

void Config::Reload()
{
	if (!std::filesystem::exists(ConfigPath)) QuitImmediate(2, "Config file does not exist.");

	ConfigPath = std::filesystem::canonical(ConfigPath);
	DeviceNames.clear();

	std::ifstream configFile { ConfigPath };
	if (!configFile) QuitImmediate(2, "Failed to open config file.");

	bool bDevicesSpecifiedViaCLI = !DeviceNames.empty();

	std::unordered_map<std::string_view, std::vector<std::pair<std::string, std::string>>> hotkeyConfigs;

	std::string configSection;

	std::string line;
	while (std::getline(configFile, line))
	{
		if (line.empty() || line[0] == '#') continue;

		if (line[0] == '[' && line[line.size() - 1] == ']')
		{
			configSection = line.substr(1, line.size() - 2);
			continue;
		}

		std::pair<std::string_view, std::string_view> pair = SplitString(line, '=');

		if (configSection == "Devices")
		{
			if (bDevicesSpecifiedViaCLI) continue;

			if (pair.first == "Name")
				DeviceNames.emplace_back(pair.second);
			else
				QuitImmediate(1, std::format("Unknown device config key: {}", pair.first));
		}
		else if (configSection == "VirtualDevice")
		{
			if (pair.first == "Name")
				VirtualDeviceName = pair.second;
			else
				QuitImmediate(1, std::format("Unknown virtual device config key: {}", pair.first));
		}
		else if (configSection.starts_with("Hotkey."))
		{
			std::string_view configSubsection = configSection;
			configSubsection.remove_prefix(7);

			// std::unordered_map<std::string_view, std::vector<std::pair<std::string, std::string>>>::iterator it =
			// 	hotkeyConfigs.find(configSubsection);

			// if (it == hotkeyConfigs.end())
			// 	QuitImmediate(1, std::format("Unknown hotkey config section: {}", configSection));

			// it->second.emplace_back(pair);

			hotkeyConfigs.try_emplace(configSubsection);
			hotkeyConfigs[configSubsection].emplace_back(pair);
		}
		else
		{
			QuitImmediate(1, std::format("Unknown config section: {}", configSection));
		}
	}
}

std::pair<std::string_view, std::string_view> Config::SplitString(std::string_view str, char delimiter) const
{
	ulong pos = str.find(delimiter);

	std::string_view lhs = str.substr(0, pos);
	std::string_view rhs = str.substr(pos + 1);

	lhs.remove_prefix(lhs.find_first_not_of(' '));
	lhs.remove_suffix(lhs.size() - lhs.find_last_not_of(' ') - 1);
	rhs.remove_prefix(rhs.find_first_not_of(' '));
	rhs.remove_suffix(rhs.size() - rhs.find_last_not_of(' ') - 1);

	return { lhs, rhs };
}

void Config::CreateConfigIfMissing() const
{
	if (std::filesystem::exists(ConfigPath)) return;

	std::filesystem::path parentPath = ConfigPath.parent_path();

	if (!std::filesystem::exists(parentPath))
	{
		bool bCreated = std::filesystem::create_directories(parentPath);
		if (!bCreated) QuitImmediate(2, std::format("Failed to create config directory at {}", parentPath.string()));
	}

	std::ofstream configFile { ConfigPath };
	if (!configFile) QuitImmediate(2, std::format("Failed to create config file at {}", ConfigPath.string()));

	configFile << R"([Devices]
# Name of device(s) to grab input from. See output from evtest --list-devices.
# Specify multiple times for multiple devices
# Name = <human readable name>
)";
}
