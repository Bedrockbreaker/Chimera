#pragma once

#include <libevdevxx/Device.hpp>
#include <vector>

namespace udev
{
	class device;
}

struct DeviceDescription;

/// Holds a collection of devices by their path
class DevicePathMap
{
private:
	/// The device paths
	std::vector<std::filesystem::path> Devices;

	/// A map from device info hash to device index
	std::vector<std::pair<int32_t, int32_t>> HashToDeviceIndex;

public:
	/// Add a device
	void AddDevice(const DeviceDescription& device);

	/// Get a device by its human-readable name
	const std::shared_ptr<const std::filesystem::path> GetByName(std::string_view name) const;
};
