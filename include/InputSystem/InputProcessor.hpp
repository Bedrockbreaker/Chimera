#pragma once

#include <libevdevxx/evdevxx.hpp>
#include <memory>
#include <vector>

#include "InputAction.hpp"
#include "InputBindings/InputBinding.hpp"
#include "IO.hpp"

class Config;
struct DevicePathMap;
struct input_event;

/// Manages device grabbing and reading input
class InputProcessor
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
	std::shared_ptr<IO> Input;

	/// The hotkeys to monitor
	std::vector<std::unique_ptr<InputAction>> InputActions;

	/// The epoll file descriptor
	int32_t EpollFd;

public:
	InputProcessor(IO& inputState) : Input(std::shared_ptr<IO>(&inputState)) {}

	~InputProcessor();

	/// Initialize, grabbing input from devices specified in config
	void Initialize(const Config& config, std::vector<std::unique_ptr<InputAction>>&& inputAction);

	/// Starts reading input from all devices.
	void StartReadingInput(const ThreadSpawnBehavior spawnBehavior);

private:
	/// Read input from all devices
	void ReadInputInternal();
};
