#include <atomic>
#include <chrono>
#include <cstdio>
#include <dbus-cxx.h>
#include <fstream>
#include <libevdevxx/evdevxx.hpp>
#include <libevdevxx/Uinput.hpp>
#include <linux/input-event-codes.h>
#include <poll.h>
#include <thread>
#include <udev++.hpp>
#include <udev++/device.hpp>
#include <udev++/enumerate.hpp>
#include <unordered_map>

#include "generated/dbus/KWinScriptingProxy.h"
#include "org_kde_kwin_ScriptingProxy.h"
#include "ScriptHandle.hpp"
#include "Stopwatch.hpp"

const int32_t ITERATIONS = 10'000;

std::string										   KEYBOARD_ID;
std::string										   KEYBOARD_ID_2;
std::atomic<int32_t>							   ITERATION = 0;
std::atomic<bool>								   APPLICATION_RUNNING = true;
std::mutex										   MUTEX;
Stopwatch										   STOPWATCH;
std::shared_ptr<DBus::Dispatcher>				   DBUS_DISPATCHER;
std::shared_ptr<DBus::Connection>				   DBUS_CONNECTION;
std::shared_ptr<KWin::KWinScriptingProxy>		   KWIN_PROXY;
std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> KWIN_INTERFACE;
// std::shared_ptr<DBus::Object>					   PERSISTENT_OBJ;
std::shared_ptr<DBus::Object> QUERY_OBJ;
// ScriptHandle									   PERSISTENT_SCRIPT;
// std::shared_ptr<DBus::ObjectProxy>				   PERSISTENT_SCRIPT_PROXY;
evdev::Device								 CHIMERA_DEVICE;
evdev::Uinput								 UINPUT;
int32_t										 MOUSE_Y = 1;
int32_t										 MOUSE_X = 1;
std::unordered_map<std::string, std::string> DEVICE_NAMES_TO_DEVNODES;

void query_window_geometry()
{
	std::scoped_lock<std::mutex> lock { MUTEX };

	ScriptHandle script { KWIN_INTERFACE,
						  "/home/bedrock/Projects/Chimera/src/kwin_scripts/query_window_geometry.js",
						  "bedrock_chimera_query" };

	int32_t script_id = script.load();
	script.run(DBUS_CONNECTION);
}

std::unordered_map<std::string, std::string> find_input_device_names()
{
	std::unordered_map<std::string, std::string> device_names_to_devnodes;

	udev::enumerate enumerator;

	enumerator.match_subsystem("input");

	std::vector<udev::device> devices = enumerator.get();
	std::ifstream			  friendly_name_file;
	std::string				  friendly_name;

	for (udev::device& device : devices)
	{
		if (device.is_valid())
		{
			std::string devnode = device.devnode();
			if (devnode.empty()) continue;

			std::string friendly_name_path = device.syspath() + "/device/name";

			friendly_name_file.open(friendly_name_path);
			std::getline(friendly_name_file, friendly_name);
			friendly_name_file.close();

			device_names_to_devnodes[friendly_name] = devnode;
		}
	}

	return device_names_to_devnodes;
}

std::string find_input_device(std::string_view name)
{
	return DEVICE_NAMES_TO_DEVNODES[name.data()];
}

void handle_hotkey()
{
	if (ITERATION == ITERATIONS)
	{
		std::printf("Average Time: %f\n", STOPWATCH.time().count() / static_cast<double>(ITERATIONS));
		APPLICATION_RUNNING = false;
		return;
	}
	ITERATION++;

	query_window_geometry();
}

void read_keyboard()
{
	evdev::Device keyboard_device { KEYBOARD_ID };
	evdev::Device keyboard_device_2 { KEYBOARD_ID_2 };

	pollfd fds[] = {
		{ .fd = keyboard_device.get_fd(), .events = POLLIN },
		{
			.fd = keyboard_device_2.get_fd(),
			.events = POLLIN,
		 }
	};

	evdev::Event event;

	while (APPLICATION_RUNNING)
	{
		int32_t rc = poll(fds, 2, -1);
		if (rc < 0) continue;

		evdev::ReadStatus status;

		if (fds[0].revents & POLLIN)
			status = keyboard_device.read(event);
		else if (fds[1].revents & POLLIN)
			status = keyboard_device_2.read(event);

		if (status != evdev::ReadStatus::success) continue;

		switch (event.code)
		{
			case KEY_ESC:
				APPLICATION_RUNNING = false;
				break;
			case KEY_MICMUTE:
			{
				if (event.value != 1) continue;
				STOPWATCH.start();
				handle_hotkey();
				break;
			}
		}
	}
}

void setup_chimera_device()
{
	CHIMERA_DEVICE.set_name("Chimera Virtual Input Device");
	CHIMERA_DEVICE.enable_rel(evdev::Code { REL_X });
	CHIMERA_DEVICE.enable_rel(evdev::Code { REL_Y });
	CHIMERA_DEVICE.enable_key(evdev::Code { BTN_LEFT });
	CHIMERA_DEVICE.enable_key(evdev::Code { KEY_INSERT });
	CHIMERA_DEVICE.enable_key(evdev::Code { KEY_MICMUTE });

	UINPUT = evdev::Uinput(CHIMERA_DEVICE);
}

void write_to_uinput(int32_t x, int32_t y, int32_t width, int32_t height, int32_t cursorX, int32_t cursorY)
{
	if (MOUSE_X > 0 && cursorX >= x + width - 1) MOUSE_X = -1;
	if (MOUSE_X < 0 && cursorX <= x + 1) MOUSE_X = 1;

	if (MOUSE_Y > 0 && cursorY >= y + height - 1) MOUSE_Y = -1;
	if (MOUSE_Y < 0 && cursorY <= y + 1) MOUSE_Y = 1;

	UINPUT.write_rel(evdev::Code { REL_X }, MOUSE_X);
	UINPUT.write_rel(evdev::Code { REL_Y }, MOUSE_Y);

	UINPUT.write_key(evdev::Code { KEY_INSERT }, true);
	UINPUT.write_key(evdev::Code { KEY_INSERT }, false);

	UINPUT.flush();

	std::thread(handle_hotkey).detach();
}

// void write_to_uinput2()
// {
// 	if (ITERATION == ITERATIONS - 1)
// 	{
// 		std::printf("Average Time: %f\n", STOPWATCH.time().count() / static_cast<double>(ITERATIONS));
// 		APPLICATION_RUNNING = false;
// 		return;
// 	}
// 	ITERATION++;

// 	UINPUT.write_key(evdev::Code { KEY_MICMUTE }, true);
// 	UINPUT.write_key(evdev::Code { KEY_MICMUTE }, false);

// 	UINPUT.flush();
// }

// int32_t persistent_handler(std::string_view _)
// {
// 	if (ITERATION == 0)
// 	{
// 		STOPWATCH.start();
// 	}

// 	query_window_geometry();

// 	return 0;
// }

// int32_t persistent_handler_2(std::string_view _)
// {
// 	std::thread(write_to_uinput2).detach();

// 	return 0;
// }

int32_t query_window_geometry_handler(std::string_view geometry)
{
	float x;
	float y;
	float width;
	float height;
	float cursorX;
	float cursorY;
	std::sscanf(
		geometry.data(),
		"{\"x\":%f,\"y\":%f,\"width\":%f,\"height\":%f,\"cursorX\":%f,\"cursorY\":%f}",
		&x,
		&y,
		&width,
		&height,
		&cursorX,
		&cursorY);

	write_to_uinput(x, y, width, height, cursorX, cursorY);

	return 0;
}

void start_dbus_server()
{
	DBUS_DISPATCHER = DBus::StandaloneDispatcher::create();
	DBUS_CONNECTION = DBUS_DISPATCHER->create_connection(DBus::BusType::SESSION);

	if (DBUS_CONNECTION->request_name("bedrock.chimera", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
	{
		throw std::runtime_error("Failed to acquire bus name.");
	}

	// PERSISTENT_OBJ = DBUS_CONNECTION->create_object("/persistent", DBus::ThreadForCalling::DispatcherThread);
	// PERSISTENT_OBJ->create_method<int32_t(std::string)>(
	// 	"bedrock.chimera.scripting", "return", sigc::ptr_fun(persistent_handler));
	// PERSISTENT_OBJ->create_method<int32_t(std::string)>(
	// 	"bedrock.chimera.scripting", "end", sigc::ptr_fun(persistent_handler_2));

	QUERY_OBJ = DBUS_CONNECTION->create_object("/query", DBus::ThreadForCalling::DispatcherThread);
	QUERY_OBJ->create_method<int32_t(std::string)>(
		"bedrock.chimera.scripting", "return", sigc::ptr_fun(query_window_geometry_handler));

	KWIN_PROXY = KWin::KWinScriptingProxy::create(DBUS_CONNECTION);
	KWIN_INTERFACE = KWIN_PROXY->getorg_kde_kwin_ScriptingInterface();

	// PERSISTENT_SCRIPT = { KWIN_INTERFACE,
	// 					  "/home/bedrock/Projects/Chimera/src/kwin_scripts/persistent.js",
	// 					  "bedrock_chimera_persistent" };

	// PERSISTENT_SCRIPT.load();
	// PERSISTENT_SCRIPT.run(DBUS_CONNECTION);
}

int main()
{
	DEVICE_NAMES_TO_DEVNODES = std::move(find_input_device_names());
	KEYBOARD_ID = find_input_device("Dell WMI hotkeys");
	KEYBOARD_ID_2 = find_input_device("HID 0d62:3740 Keyboard");

	setup_chimera_device();
	start_dbus_server();

	std::thread keyboard_thread(read_keyboard);
	keyboard_thread.join();

	// PERSISTENT_SCRIPT.unload();

	return 0;
}
