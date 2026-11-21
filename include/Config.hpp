#pragma once

#include <filesystem>
#include <string>
#include <vector>

/// Manages command line arguments and global configuration
class Config
{
private:
	/// Path to config file.
	std::filesystem::path ConfigPath;

	/// List of device names to grab input from.
	std::vector<std::string> DeviceNames;

public:
	///
	/// Parse command line arguments and load configuration data.
	/// @return The first error message and exit code, or empty string if successful.
	///
	std::pair<int32_t, std::string> Parse(int32_t argc, char* argv[]);

	///
	/// Load config file at the specified path
	/// @return The first error message and exit code, or empty string if successful.
	///
	std::pair<int32_t, std::string> ApplyConfig(const std::string_view path);

	///
	/// Reloads configuration data from the current config path.
	/// @return The first error message and exit code, or empty string if successful.
	///
	std::pair<int32_t, std::string> Reload();

	/// Get the device names to grab input from
	const std::vector<std::string>& GetDeviceNames() const { return DeviceNames; }

private:
	///
	/// Splits a string into two parts, separated by the specified delimiter.
	///
	/// Trims leading and trailing whitespace from each part.
	///
	std::pair<std::string_view, std::string_view> SplitString(std::string_view str, char delimiter) const;

	///
	/// Creates the default config file if it doesn't exist.
	/// @return The first error message and exit code, or empty string if successful.
	///
	std::pair<int32_t, std::string> CreateConfigIfMissing() const;
};
