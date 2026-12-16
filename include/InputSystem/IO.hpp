#pragma once

#include <libevdevxx/evdevxx.hpp>

#include "InputSystem/DeviceState.hpp"

class Config;
struct DevicePathMap;

class IO
{
private:
	DeviceState VirtualState {};

	DeviceState OutState {};

	std::vector<DeviceState> PhysicalDeviceStates;

	std::vector<evdev::Device> PhysicalDevices;

	DeviceState AggregatedPhysicalState {};

	KeyBitmask SuppressedPhysicalKeys {};

	std::vector<KeyBitmask> SuppressedIndividualDeviceKeys;

	evdev::Device VirtualDevice {};

	evdev::Uinput VirtualUInput {};

public:
	static IO Create(const Config& config);

	~IO();

	IO(IO&& other) = default;

	IO& operator=(IO&& other) = default;

	IO(IO& other) = delete;

	IO& operator=(IO& other) = delete;

	inline std::vector<evdev::Device>& GetDevices() { return PhysicalDevices; }

	inline const DeviceState& GetAggregatedPhysicalState() const { return AggregatedPhysicalState; }

	inline DeviceState& GetAggregatedPhysicalState() { return AggregatedPhysicalState; }

	inline const DeviceState& GetDeviceState(int32_t deviceId) const { return PhysicalDeviceStates[deviceId]; }

	inline DeviceState& GetDeviceState(int32_t deviceId) { return PhysicalDeviceStates[deviceId]; }

	inline const KeyBitmask& GetAggregatedPhysicalKeymask() const { return AggregatedPhysicalState.GetKeys(); }

	inline KeyBitmask& GetAggregatedPhysicalKeymask() { return AggregatedPhysicalState.GetKeys(); }

	inline int32_t ReadAnyCode(evdev::TypeCode typeCode, bool bIncludeVirtual = false) const
	{
		return bIncludeVirtual ? OutState.GetCode(typeCode) : AggregatedPhysicalState.GetCode(typeCode);
	}

	inline int32_t ReadOtherCode(evdev::TypeCode typeCode, bool bIncludeVirtual = false) const
	{
		return bIncludeVirtual ? OutState.GetOtherCodes().GetCode(typeCode)
							   : AggregatedPhysicalState.GetOtherCodes().GetCode(typeCode);
	}

	inline bool ReadKey(evdev::Code keyCode, bool bIncludeVirtual = false) const
	{
		return bIncludeVirtual ? OutState.GetKeys().GetKey(keyCode) : AggregatedPhysicalState.GetKeys().GetKey(keyCode);
	}

	void SetPhysicalTypeCode(int32_t deviceId, evdev::TypeCode typeCode, int32_t state);

	void SetPhysicalTypeCode_NoUpdateOutput(int32_t deviceId, evdev::TypeCode typeCode, int32_t state);

	void PushPhysicalInputToOutput(evdev::TypeCode typeCode);

	void Write(evdev::TypeCode typeCode, int32_t state);

	void Write(evdev::Code keyCode, bool bState);

	inline void WriteChord(const std::vector<evdev::Code>& keyCodes)
	{
		for (evdev::Code keyCode : keyCodes)
			Write(keyCode, true);
		for (int32_t i = keyCodes.size() - 1; i >= 0; i--)
			Write(keyCodes[i], false);
	}

	inline void WriteKeyUpDown(evdev::Code keyCode)
	{
		Write(keyCode, true);
		Write(keyCode, false);
	}

	inline void FlushOutput() { VirtualUInput.flush(); }

	inline bool GetPhysicalKeySuppressed(evdev::Code keyCode) const { return SuppressedPhysicalKeys.GetKey(keyCode); }

	inline bool GetPhysicalKeySuppressed(int32_t deviceId, evdev::Code keyCode) const
	{
		return SuppressedIndividualDeviceKeys[deviceId].GetKey(keyCode);
	}

	void SetSuppressPhysicalKey(evdev::Code keyCode, bool bSuppress);

	void SetSuppressPhysicalKey(int32_t deviceId, evdev::Code keyCode, bool bSuppress);

private:
	static DevicePathMap GatherInputDevices();

	IO(uint64_t physicalDeviceCount);

	void SyncPhysicalDeviceState(int32_t deviceId);

	void InitializeVirtualDevice(std::string_view deviceName);

	void UpdateOutputState(evdev::TypeCode typeCode);
};
