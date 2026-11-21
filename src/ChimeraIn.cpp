#include "ChimeraIn.hpp"

#include <fstream>
#include <iostream>
#include <linux/input.h>
#include <sys/epoll.h>
#include <thread>
#include <udev++/enumerate.hpp>

#include "Config.hpp"
#include "DeviceDescription.hpp"
#include "DevicePathMap.hpp"
#include "Program.hpp"

ChimeraIn::~ChimeraIn()
{
	for (evdev::Device& device : Devices)
		epoll_ctl(EpollFd, EPOLL_CTL_DEL, device.get_fd(), nullptr);
	close(EpollFd);

	for (evdev::Device& device : Devices)
		device.ungrab();
}

std::pair<int32_t, std::string>
	ChimeraIn::Initialize(const Config& config, std::vector<std::unique_ptr<Hotkey>>&& hotkeys)
{
	Hotkeys = std::move(hotkeys);
	for (std::unique_ptr<Hotkey>& hotkey : Hotkeys)
		hotkey->Initialize();

	DevicePathMap inputDevices = GatherInputDevices();

	for (const std::string& deviceName : config.GetDeviceNames())
	{
		std::shared_ptr<std::filesystem::path> devicePath = inputDevices.GetByName(deviceName);
		if (!devicePath) return { 3, std::format("Failed to find device {}", deviceName) };

		Devices.emplace_back(evdev::Device { *devicePath });
		Devices.back().grab();
	}

	return { 0, std::string {} };
}

DevicePathMap ChimeraIn::GatherInputDevices() const
{
	DevicePathMap inputDevices;

	udev::enumerate enumerator;
	enumerator.match_subsystem("input");

	std::vector<udev::device> devices = enumerator.get();
	std::string				  devNode;
	std::string				  friendlyNamePath;
	std::ifstream			  friendlyNameFile;
	std::string				  friendlyName;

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

std::pair<int32_t, std::string> ChimeraIn::StartReadingInput(const ThreadSpawnBehavior spawnBehavior)
{
	EpollFd = epoll_create(Devices.size());

	for (int32_t i = 0; i < Devices.size(); ++i)
	{
		epoll_event event { EPOLLIN, { .fd = Devices[i].get_fd() } };
		int32_t		result = epoll_ctl(EpollFd, EPOLL_CTL_ADD, Devices[i].get_fd(), &event);

		if (result == -1) return { 4, std::format("Failed to add device {} to epoll", Devices[i].get_name()) };
	}

	if (spawnBehavior == ThreadSpawnBehavior::Joined)
	{
		ReadInputInternal();
	}
	else
	{
		Program::Instance.AddThreadToWait(std::thread { &ChimeraIn::ReadInputInternal, this });
	}

	return { 0, std::string {} };
}

void ChimeraIn::ReadInputInternal()
{
	int32_t					 timeout = -1;
	std::vector<epoll_event> eventBuffer { Devices.size() };

	input_event event;

	while (Program::Instance.IsRunning())
	{
		int32_t numEvents = epoll_wait(EpollFd, eventBuffer.data(), Devices.size(), timeout);
		if (numEvents == -1) break;

		for (int32_t i = 0; i < eventBuffer.size(); i++)
		{
			if (!(eventBuffer[i].events & EPOLLIN)) continue;

			int32_t bytesRead = read(eventBuffer[i].data.fd, &event, sizeof(input_event));
			if (bytesRead != sizeof(input_event)) continue;

			for (const std::unique_ptr<Hotkey>& hotkey : Hotkeys)
			{
				if (event.code != hotkey->Key) continue;
				bool bSuccess = hotkey->Activate();
				if (bSuccess) break;
			}
		}
	}

	std::println(std::cout, "Input thread exiting");
}
