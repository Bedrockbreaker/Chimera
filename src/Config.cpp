#include "Config.hpp"
#include "Chimera.hpp"

#include <format>
#include <fstream>
#include <string>

std::pair<int32_t, std::string> Config::Parse(int32_t argc, char* argv[])
{
	for (int32_t i = 1; i < argc; i++)
	{
		std::string_view arg { argv[i] };

		if (arg == "--config" || arg == "-c")
		{
			if (!ConfigPath.empty()) return { 1, "Multiple config paths specified, only one allowed." };
			if (i == argc - 1) return { 1, "No config path specified." };

			ConfigPath = argv[++i];
		}
		else if (arg == "--device" || arg == "-d")
		{
			if (i == argc - 1) return { 1, "No device name specified." };

			DeviceNames.emplace_back(argv[++i]);
		}
		else if (arg == "--version" || arg == "-v")
		{
			return { 0, CHIMERA_VERSION.data() };
		}
		else if (arg == "--help" || arg == "-h")
		{
			return { 0, GetHelp(argv[0]) };
		}
		else
		{
			return { 1, std::format("Unknown argument: {}", arg) };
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

		std::pair<int32_t, std::string> result = CreateConfigIfMissing();
		if (result.first != 0) return result;
	}

	std::pair<int32_t, std::string> result = Reload();
	if (result.first != 0) return result;

	if (DeviceNames.empty()) return { 1, "No device names specified." };

	return { 0, std::string {} };
}

std::pair<int32_t, std::string> Config::ApplyConfig(const std::string_view path)
{
	ConfigPath = path;
	return Reload();
}

std::pair<int32_t, std::string> Config::Reload()
{
	if (!std::filesystem::exists(ConfigPath)) return { 2, "Config file does not exist." };

	ConfigPath = std::filesystem::canonical(ConfigPath);
	DeviceNames.clear();

	std::ifstream configFile { ConfigPath };
	if (!configFile) return { 2, "Failed to open config file." };

	bool bDevicesSpecifiedViaCLI = !DeviceNames.empty();

	// For storing which section of the config file we're in
	std::string context;

	std::string line;
	while (std::getline(configFile, line))
	{
		if (line.empty() || line[0] == '#') continue;

		if (line[0] == '[' && line[line.size() - 1] == ']')
		{
			context = line.substr(1, line.size() - 2);
			continue;
		}

		std::pair<std::string_view, std::string_view> pair = SplitString(line, '=');

		if (context == "Devices")
		{
			if (bDevicesSpecifiedViaCLI) continue;

			if (pair.first == "Name")
				DeviceNames.emplace_back(pair.second);
			else
				return { 1, std::format("Unknown device config key: {}", pair.first) };
		}
		else
		{
			return { 1, std::format("Unknown config section: {}", context) };
		}
	}

	return { 0, std::string {} };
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

std::pair<int32_t, std::string> Config::CreateConfigIfMissing() const
{
	if (std::filesystem::exists(ConfigPath)) return { 0, std::string {} };

	std::filesystem::path parentPath = ConfigPath.parent_path();

	if (!std::filesystem::exists(parentPath))
	{
		bool bCreated = std::filesystem::create_directories(parentPath);
		if (!bCreated) return { 2, std::format("Failed to create config directory at {}", parentPath.string()) };
	}

	std::ofstream configFile { ConfigPath };
	if (!configFile) return { 2, std::format("Failed to create config file at {}", ConfigPath.string()) };

	configFile << R"([Devices]
# Name of device(s) to grab input from. See output from evtest --list-devices.
# Specify multiple times for multiple devices
# Name = <human readable name>
)";

	return { 0, std::string {} };
}
