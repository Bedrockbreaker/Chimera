#pragma once

#include <dbus-cxx.h>

#include "KWin/ScriptRunner.hpp"

class IPC
{
private:
	std::shared_ptr<DBus::Dispatcher> Dispatcher;

	std::shared_ptr<DBus::Connection> Connection;

	ScriptRunner Runner;

public:
	IPC()
		: Dispatcher(DBus::StandaloneDispatcher::create()),
		  Connection(Dispatcher->create_connection(DBus::BusType::SESSION)),
		  Runner(Connection)
	{
	}

	void StartServer();

	std::shared_ptr<DBus::Connection> GetConnection() { return Connection->shared_from_this(); }

	ScriptRunner& GetScriptRunner() { return Runner; }
};
