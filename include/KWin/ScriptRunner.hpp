#pragma once

#include <dbus-cxx.h>
#include <functional>

#include "Core/ScriptHandle.hpp"
#include "KWin/Types.hpp"

class ScriptRunner
{
private:
	std::shared_ptr<DBus::Connection> Connection;

	std::shared_ptr<DBus::ObjectProxy> KWinScriptingObject;

	std::shared_ptr<DBus::InterfaceProxy> KWinScriptingInterface;

	std::shared_ptr<DBus::MethodProxy<int32_t(std::string, std::string)>> KWinLoadScript;

	std::shared_ptr<DBus::MethodProxy<bool(std::string)>> KWinUnloadScript;

	std::vector<ScriptHandle> ActiveScripts;

public:
	ScriptRunner(std::shared_ptr<DBus::Connection> connection) : Connection(connection) {}

	void Initialize();

	/// Query KWin about the active window.
	void GetActiveWindow(std::function<KWin::GetWindowT> callback);

	/// Query KWin about the top-most main window that the mouse is over.
	void GetHoveredWindow(std::function<KWin::GetWindowT> callback);

	/// Activate the top-most main window the mouse is over, then return its info.
	void ActivateAndGetHoveredWindow(std::function<KWin::GetWindowT> callback);

	/// Close the active window.
	void CloseActiveWindow(std::function<void()> callback = nullptr);

private:
	ScriptHandle& LoadScript(std::filesystem::path file, std::string_view scriptId);
};
