#pragma once

#include <condition_variable>
#include <dbus-cxx.h>

#include "KWin/ScriptRunner.hpp"

class IPC
{
private:
	std::shared_ptr<DBus::Dispatcher> Dispatcher;

	std::shared_ptr<DBus::Connection> Connection;

	ScriptRunner Runner;

	std::mutex PendingChildrenMutex;

	std::mutex ChildCreationMutex;

	std::condition_variable ReaperNotifier;

	std::unordered_map<int32_t, std::promise<int32_t>> PendingChildren;

public:
	IPC()
		: Dispatcher(DBus::StandaloneDispatcher::create()),
		  Connection(Dispatcher->create_connection(DBus::BusType::SESSION)),
		  Runner(Connection)
	{
	}

	void StartServer();

	inline std::shared_ptr<DBus::Connection> GetConnection() { return Connection->shared_from_this(); }

	inline ScriptRunner& GetScriptRunner() { return Runner; }

	inline std::future<int32_t>
		LaunchProcess_NoPATHLookup(const std::string& path, const std::vector<std::string>& args)
	{
		return LaunchProcess_Internal<false>(path, args);
	}

	inline std::future<int32_t> LaunchProcess(const std::string& file, const std::vector<std::string>& args)
	{
		return LaunchProcess_Internal<true>(file, args);
	}

private:
	std::vector<char*> GetArgs(const std::string& arg0, const std::vector<std::string>& args);

	template <bool bUsePath>
	std::future<int32_t> LaunchProcess_Internal(const std::string& program, const std::vector<std::string>& args);

	void ReapChildren();
};
