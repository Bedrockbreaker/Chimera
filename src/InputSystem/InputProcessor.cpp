#include "InputSystem/InputProcessor.hpp"

#include "Core/Config.hpp"
#include "Core/Program.hpp"
#include <libevdev/libevdev.h>
#include <libevdevxx/Code.hpp>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <strings.h>
#include <sys/epoll.h>

InputProcessor::~InputProcessor()
{
	ASSERT(Input != nullptr, "InputState is null", true, false);

	for (evdev::Device& device : Input->GetDevices())
		epoll_ctl(EpollFd, EPOLL_CTL_DEL, device.get_fd(), nullptr);

	close(EpollFd);
}

void InputProcessor::Initialize(const Config& config, std::vector<std::unique_ptr<InputAction>>&& inputActions)
{
	InputActions = std::move(inputActions);

	for (std::unique_ptr<InputAction>& inputAction : InputActions)
		inputAction->Initialize();
}

void InputProcessor::StartReadingInput(const ThreadSpawnBehavior spawnBehavior)
{
	ASSERT(Input != nullptr);

	std::vector<evdev::Device>& devices = Input->GetDevices();
	int32_t						deviceCount = devices.size();

	EpollFd = epoll_create(deviceCount);

	for (int32_t i = 0; i < deviceCount; ++i)
	{
		epoll_event event { EPOLLIN, { .fd = devices[i].get_fd() } };
		int32_t		result = epoll_ctl(EpollFd, EPOLL_CTL_ADD, devices[i].get_fd(), &event);

		if (result == -1) QuitImmediate(4, std::format("Failed to add device \"{}\" to epoll", devices[i].get_name()));
	}

	if (spawnBehavior == ThreadSpawnBehavior::Joined)
		ReadInputInternal();
	else
		Program::Instance.AddThreadToWait(std::thread { &InputProcessor::ReadInputInternal, this });
}

void InputProcessor::ReadInputInternal()
{
	ASSERT(Input != nullptr);

	std::vector<evdev::Device>& devices = Input->GetDevices();
	int32_t						deviceCount = devices.size();

	int32_t					 timeout = -1;
	std::vector<epoll_event> eventBuffer { static_cast<uint64_t>(deviceCount) };

	input_event event;

	while (Program::Instance.IsRunning())
	{
		int32_t numEvents = epoll_wait(EpollFd, eventBuffer.data(), deviceCount, timeout);
		if (numEvents == -1)
		{
			// If the error set by epoll_wait is due to an interruption by a system call, just retry.
			if (errno == EINTR) continue;

			QuitImmediate(9, "Error polling devices: " + std::to_string(errno));
		}

		for (int32_t i = 0; i < eventBuffer.size(); i++)
		{
			if (!(eventBuffer[i].events & EPOLLIN)) continue;

			int32_t bytesRead = read(eventBuffer[i].data.fd, &event, sizeof(input_event));
			if (bytesRead != sizeof(input_event)) continue;

			int32_t deviceId;

			// FIXME: Use look up table or something
			for (int32_t deviceIndex = 0; deviceIndex < deviceCount; deviceIndex++)
			{
				evdev::Device& device = devices[deviceIndex];
				if (device.get_fd() == eventBuffer[i].data.fd)
				{
					deviceId = deviceIndex;
					break;
				}
			}

			// Skill issue if deviceId is not valid at this point
			InputEvent myEvent { event.time, event.type, event.code, event.value, deviceId };

			evdev::Type		eventType { event.type };
			evdev::Code		eventCode { event.code };
			evdev::TypeCode typeCode { eventType, eventCode };

			Input->SetPhysicalTypeCode_NoUpdateOutput(deviceId, typeCode, event.value);

			// if (event.type == EV_KEY) KeyBuffer.PushBack({ event, deviceId });

			for (const std::unique_ptr<InputAction>& hotkey : InputActions)
			{
				hotkey->Process(myEvent);

				// for (evdev::Code& suppressedKey : suppressedKeys)
				// {
				// KeyBuffer.Remove(suppressedKey, deviceId);
				// Suppress(suppressedKey);
				// }

				// if (event.type == EV_KEY && event.code == KEY_ESC && hotkey->GetName() == "Emergency Exit")
				// {
				// }
			}

			Input->PushPhysicalInputToOutput(typeCode);
		}

		Input->FlushOutput();
	}

	for (std::unique_ptr<InputAction>& hotkey : InputActions)
		hotkey->Deinitialize();
}
