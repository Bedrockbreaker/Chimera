#include "InputSystem/IO.hpp"

#include <fstream>
#include <libevdevxx/evdevxx.hpp>
#include <udev++.hpp>

#include "Core/Config.hpp"
#include "Core/Program.hpp"
#include "InputSystem/DeviceDescription.hpp"
#include "InputSystem/DevicePathMap.hpp"

IO IO::Create(const Config& config)
{
	DevicePathMap inputDevices = GatherInputDevices();

	const std::vector<std::string>& deviceNames = config.GetDeviceNames();
	std::string_view				deviceName;

	IO result { deviceNames.size() };

	for (int32_t i = 0; i < deviceNames.size(); i++)
	{
		deviceName = deviceNames[i];

		std::shared_ptr<const std::filesystem::path> devicePath = inputDevices.GetByName(deviceName);
		if (!devicePath) QuitImmediate(3, std::format("Failed to find device \"{}\"", deviceName));

		evdev::Device& device = result.PhysicalDevices.emplace_back(*devicePath);

		try
		{
			device.grab();
		}
		catch (const std::system_error& error)
		{
			QuitImmediate(3, std::format("Failed to grab device \"{}\": {}", deviceName, error.what()));
		}

		result.SyncPhysicalDeviceState(i);
	}

	result.InitializeVirtualDevice(config.GetVirtualDeviceName());

	return result;
}

IO::~IO()
{
	for (evdev::Device& device : PhysicalDevices)
		device.ungrab();
}

void IO::SetPhysicalTypeCode(int32_t deviceId, evdev::TypeCode typeCode, int32_t state)
{
	SetPhysicalTypeCode_NoUpdateOutput(deviceId, typeCode, state);

	PushPhysicalInputToOutput(typeCode);
}

void IO::SetPhysicalTypeCode_NoUpdateOutput(int32_t deviceId, evdev::TypeCode typeCode, int32_t state)
{
	PhysicalDeviceStates[deviceId].SetCode(typeCode, state);

	if (SuppressedIndividualDeviceCodes[deviceId].Get(typeCode)) return;

	for (int32_t i = 0; i < PhysicalDevices.size(); i++)
	{
		int32_t physicalState = PhysicalDeviceStates[i].GetCode(typeCode);
		if (std::abs(state) < std::abs(physicalState)) state = physicalState;
	}

	AggregatedPhysicalState.SetCode(typeCode, state);
}

void IO::PushPhysicalInputToOutput(evdev::TypeCode typeCode)
{
	if (SuppressedPhysicalCodes.Get(typeCode)) return;

	int32_t virtualState = VirtualState.GetCode(typeCode);
	int32_t physicalState = AggregatedPhysicalState.GetCode(typeCode);

	int32_t state = std::abs(virtualState) < std::abs(physicalState) ? physicalState : virtualState;
	OutState.SetCode(typeCode, state);

	VirtualUInput.write(typeCode, state);
}

// BUG: Suppressing/writing will automatically flush physical inputs to the output state.
// This can be bad if wanting to suppress/write multiple codes before physical input is flushed.

void IO::Write(evdev::TypeCode typeCode, int32_t state)
{
	VirtualState.SetCode(typeCode, state);

	if (SuppressedPhysicalCodes.Get(typeCode))
	{
		OutState.SetCode(typeCode, state);
	}
	else
	{
		int32_t physicalState = AggregatedPhysicalState.GetCode(typeCode);
		if (std::abs(state) < std::abs(physicalState)) state = physicalState;

		OutState.SetCode(typeCode, state);
	}

	// FIXME: This writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write(typeCode, state);
}

void IO::Write(evdev::Code keyCode, bool bState)
{
	VirtualState.GetKeys().SetKey(keyCode, bState);

	if (SuppressedPhysicalCodes.Get(evdev::TypeCode { evdev::Type::key, keyCode }))
	{
		OutState.GetKeys().SetKey(keyCode, bState);
	}
	else
	{
		bool bPhysicalState = AggregatedPhysicalState.GetKeys().GetKey(keyCode);
		bState |= bPhysicalState;

		OutState.GetKeys().SetKey(keyCode, bState);
	}

	// FIXME: This writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write_key(keyCode, bState);
}

void IO::SetSuppressPhysicalKey(evdev::Code keyCode, bool bSuppress)
{
	SuppressedPhysicalCodes.SetTypeCode(evdev::TypeCode { evdev::Type::key, keyCode }, bSuppress);

	bool bState = VirtualState.GetKeys().GetKey(keyCode);

	if (bSuppress)
	{
		OutState.GetKeys().SetKey(keyCode, bState);
	}
	else
	{
		bState |= AggregatedPhysicalState.GetKeys().GetKey(keyCode);
		OutState.GetKeys().SetKey(keyCode, bState);
	}

	// FIXME: this writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write_key(keyCode, bState);
}

void IO::SetSuppressPhysicalCode(evdev::TypeCode typeCode, bool bSuppress)
{
	SuppressedPhysicalCodes.SetTypeCode(typeCode, bSuppress);

	int32_t state = VirtualState.GetCode(typeCode);

	if (bSuppress)
	{
		OutState.SetCode(typeCode, state);
	}
	else
	{
		int32_t physicalState = AggregatedPhysicalState.GetCode(typeCode);
		if (std::abs(state) < std::abs(physicalState)) state = physicalState;

		OutState.SetCode(typeCode, state);
	}

	// FIXME: this writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write(typeCode, state);
}

void IO::SetSuppressPhysicalKey(int32_t deviceId, evdev::Code keyCode, bool bSuppress)
{
	SuppressedIndividualDeviceCodes[deviceId].SetTypeCode(evdev::TypeCode { evdev::Type::key, keyCode }, bSuppress);

	bool bState = VirtualState.GetKeys().GetKey(keyCode);

	if (SuppressedPhysicalCodes.Get(evdev::TypeCode { evdev::Type::key, keyCode }))
	{
		OutState.GetKeys().SetKey(keyCode, bState);
	}
	else
	{
		bool bPhysicalState = false;

		for (int32_t i = 0; !bPhysicalState && i < PhysicalDeviceStates.size(); i++)
			if (!bSuppress || i != deviceId) bPhysicalState |= PhysicalDeviceStates[i].GetKeys().GetKey(keyCode);

		bState |= bPhysicalState;

		AggregatedPhysicalState.GetKeys().SetKey(keyCode, bPhysicalState);
		OutState.GetKeys().SetKey(keyCode, bState);
	}

	// FIXME: this writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write_key(keyCode, bState);
}

void IO::SetSuppressPhysicalCode(int32_t deviceId, evdev::TypeCode typeCode, bool bSuppress)
{
	SuppressedIndividualDeviceCodes[deviceId].SetTypeCode(typeCode, bSuppress);

	int32_t state = VirtualState.GetCode(typeCode);

	if (SuppressedPhysicalCodes.Get(typeCode))
	{
		OutState.SetCode(typeCode, state);
	}
	else
	{
		int32_t physicalState = 0;

		for (int32_t i = 0; i < PhysicalDevices.size(); i++)
		{
			int32_t deviceState = PhysicalDeviceStates[i].GetCode(typeCode);
			if ((!bSuppress || i != deviceId) && std::abs(physicalState) < std::abs(deviceState))
				physicalState = deviceState;
		}

		if (std::abs(state) < std::abs(physicalState)) state = physicalState;

		AggregatedPhysicalState.SetCode(typeCode, physicalState);
		OutState.SetCode(typeCode, state);
	}

	// FIXME: this writes for any value change, even if that value change didn't affect the actual OutState.
	VirtualUInput.write(typeCode, state);
}

DevicePathMap IO::GatherInputDevices()
{
	DevicePathMap inputDevices;

	udev::enumerate enumerator;
	enumerator.match_subsystem("input");

	std::vector<udev::device> devices = enumerator.get();
	std::string				  devNode;
	std::string				  friendlyNamePath;
	std::string				  friendlyName;
	std::ifstream			  friendlyNameFile;

	for (const udev::device& device : devices)
	{
		if (!device.is_valid()) continue;

		devNode = device.devnode();
		if (devNode.empty()) continue;

		friendlyNamePath = device.syspath() + "/device/name";

		friendlyNameFile.open(friendlyNamePath);
		if (!friendlyNameFile.is_open()) continue;

		std::getline(friendlyNameFile, friendlyName);
		friendlyNameFile.close();

		inputDevices.AddDevice(DeviceDescription { devNode, friendlyName });
	}

	return inputDevices;
}

IO::IO(uint64_t physicalDeviceCount)
	: PhysicalDeviceStates(physicalDeviceCount),
	  SuppressedIndividualDeviceCodes(physicalDeviceCount)
{
	PhysicalDevices.reserve(physicalDeviceCount);
}

void IO::SyncPhysicalDeviceState(int32_t deviceId)
{
	evdev::Device& device = PhysicalDevices[deviceId];

	input_event syncEvent { .type = EV_SYN, .code = SYN_REPORT, .value = 0 };
	int32_t		syncStatus = libevdev_next_event(device.data(), LIBEVDEV_READ_FLAG_FORCE_SYNC, &syncEvent);

	while (syncStatus == LIBEVDEV_READ_STATUS_SYNC)
	{
		syncStatus = libevdev_next_event(device.data(), LIBEVDEV_READ_FLAG_SYNC, &syncEvent);

		if (syncStatus == LIBEVDEV_READ_STATUS_SYNC)
			PhysicalDeviceStates[deviceId].SetCode(
				{ evdev::Type { syncEvent.type }, evdev::Code { syncEvent.code } }, syncEvent.value);
	}

	for (uint16_t type = 0; type < EV_MAX; type++)
	{
		for (uint16_t code = 0; code < TypeCodes::GetMax(type); code++)
		{
			if (!libevdev_has_event_code(device.data(), type, code)) continue;

			int32_t state = libevdev_get_event_value(device.data(), type, code);
			if (state == 0) continue;

			PhysicalDeviceStates[deviceId].SetCode(
				evdev::TypeCode { evdev::Type { type }, evdev::Code { code } }, state);
		}
	}
}

void IO::InitializeVirtualDevice(std::string_view deviceName)
{
	VirtualDevice.set_name(deviceName.data());

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_SYN); code++)
		VirtualDevice.enable(evdev::Type::syn, evdev::Code { code });

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_KEY); code++)
		VirtualDevice.enable(evdev::Type::key, evdev::Code { code });

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_REL); code++)
		VirtualDevice.enable(evdev::Type::rel, evdev::Code { code });

	// TODO: Absolute axis support
	// input_absinfo absInfo { .value = 0,
	// 						.minimum = -1'000'000, // idk
	// 						.maximum = 1'000'000,
	// 						.fuzz = 0,
	// 						.flat = 0,
	// 						.resolution = 1000 };
	// for (uint16_t code = 0; code < TypeCodes::GetMax(EV_ABS); code++)
	// 	VirtualDevice.enable_abs(evdev::Code { code }, absInfo);

	// Ignore EV_SW

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_MSC); code++)
		VirtualDevice.enable(evdev::Type::msc, evdev::Code { code });

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_LED); code++)
		VirtualDevice.enable(evdev::Type::led, evdev::Code { code });

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_SND); code++)
		VirtualDevice.enable(evdev::Type::snd, evdev::Code { code });

	// Ignore EV_REP, EV_PWD

	for (uint16_t code = 0; code < TypeCodes::GetMax(EV_FF); code++)
		VirtualDevice.enable(evdev::Type::ff, evdev::Code { code });

	// Ignore EV_FF_STATUS

	// VirtualUInput = evdev::Uinput { VirtualDevice };
	VirtualUInput.create(VirtualDevice);
}
