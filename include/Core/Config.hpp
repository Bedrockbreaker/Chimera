#pragma once

#include <filesystem>
#include <string>
#include <vector>

class InputAction;

/// Manages command line arguments and global configuration
class Config
{
private:
	/// Path to config file.
	std::filesystem::path ConfigPath;

	/// List of device names to grab input from.
	std::vector<std::string> DeviceNames;

	std::string VirtualDeviceName;

public:
	/// Parse command line arguments and load configuration data.
	void Parse(int32_t argc, char* argv[]);

	/// Load config file at the specified path
	void ApplyConfig(const std::filesystem::path& path);

	/// Reloads configuration data from the current config path.
	void Reload();

	/// Get the device names to grab input from
	const std::vector<std::string>& GetDeviceNames() const { return DeviceNames; }

	const std::string& GetVirtualDeviceName() const { return VirtualDeviceName; }

private:
	///
	/// Splits a string into two parts, separated by the specified delimiter.
	///
	/// Trims leading and trailing whitespace from each part.
	///
	std::pair<std::string_view, std::string_view> SplitString(std::string_view str, char delimiter) const;

	/// Creates the default config file if it doesn't exist.
	void CreateConfigIfMissing() const;
};
