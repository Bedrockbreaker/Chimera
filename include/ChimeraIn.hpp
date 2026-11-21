#pragma once

#include "Hotkey.hpp"
#include <libevdevxx/Device.hpp>
#include <libevdevxx/Grabber.hpp>
#include <memory>
#include <string>
#include <vector>

class Config;
struct DevicePathMap;

/// Manages device grabbing and reading input
class ChimeraIn
{
public:
	/// How to spawn threads for reading input
	enum class ThreadSpawnBehavior
	{
		/// Spawn threads
		Detached,

		/// Don't spawn threads, blocking on input reads
		Joined
	};

private:
	/// The devices to grab input from
	std::vector<evdev::Device> Devices;

	/// The hotkeys to monitor
	std::vector<std::unique_ptr<Hotkey>> Hotkeys;

	/// The epoll file descriptor
	int32_t EpollFd;

public:
	ChimeraIn() {}

	~ChimeraIn();

	///
	/// Initialize, grabbing input from devices specified in config
	/// @return The first error message and exit code, or empty string if successful.
	///
	std::pair<int32_t, std::string> Initialize(const Config& config, std::vector<std::unique_ptr<Hotkey>>&& hotkeys);

	///
	/// Starts reading input from all devices.
	/// @return The first error message and exit code, or empty string if successful.
	///
	/// Does not return threads' errors if spawnBehavior == ThreadSpawnBehavior::Detached
	///
	std::pair<int32_t, std::string> StartReadingInput(const ThreadSpawnBehavior spawnBehavior);

private:
	/// Gather information about all input devices. The value is the path to the device node.
	DevicePathMap GatherInputDevices() const;

	/// Read input from all devices
	void ReadInputInternal();
};
