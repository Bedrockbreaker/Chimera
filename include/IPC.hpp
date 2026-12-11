#pragma once

#include <dbus-cxx.h>
class IPC
{
private:
	std::shared_ptr<DBus::Dispatcher> Dispatcher;

	std::shared_ptr<DBus::Connection> Connection;

public:
	IPC();

	~IPC();

	void StartServer();
};
