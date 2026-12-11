#pragma once

#include <filesystem>
#include <string>

/// Information about each device
struct DeviceDescription
{
	/// The path to the device node (/dev/input/eventX)
	std::filesystem::path DevNodePath;

	/// The human-readable name of the device
	std::filesystem::path Name;
};

namespace std
{
	template <>
	struct hash<DeviceDescription>
	{
		std::size_t operator()(const DeviceDescription& device) const { return std::hash<std::string> {}(device.Name); }
	};
} //namespace std
