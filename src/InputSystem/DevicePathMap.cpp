#include "InputSystem/DevicePathMap.hpp"
#include "InputSystem/DeviceDescription.hpp"

#include <udev++/device.hpp>

void DevicePathMap::AddDevice(const DeviceDescription& device)
{
	std::hash<std::string> stringHasher {};
	HashToDeviceIndex.emplace_back(stringHasher(device.Name), Devices.size());
	Devices.emplace_back(device.DevNodePath);
}

const std::shared_ptr<const std::filesystem::path> DevicePathMap::GetByName(std::string_view name) const
{
	std::hash<std::string_view> stringHasher {};
	int							hash = stringHasher(name);

	for (const std::pair<int32_t, int32_t>& pair : HashToDeviceIndex)
		if (pair.first == hash) return std::make_shared<const std::filesystem::path>(Devices[pair.second]);

	return {};
}
