#pragma once

#include <cstdint>
#include <dbus-cxx.h>
#include <functional>

#include "Core/ScriptHandle.hpp"
#include "KWinScriptingProxy.h"
#include "org_kde_kwin_ScriptingProxy.h"

class ScriptRunner
{
private:
	std::shared_ptr<DBus::Connection> Connection;

	std::shared_ptr<KWin::KWinScriptingProxy> KWinScriptingObject;

	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> KWinScriptingInterface;

	std::vector<ScriptHandle> ActiveScripts;

public:
	ScriptRunner(std::shared_ptr<DBus::Connection> connection) : Connection(connection) {}

	void Initialize();

	void GetHoveredWinow(std::function<void(int32_t, int32_t)> callback);

private:
	ScriptHandle& LoadScript(std::filesystem::path file, std::string_view scriptId);
};
