#pragma once

#include <dbus-cxx.h>
#include <string>

#include "org_kde_kwin_ScriptingProxy.h"

struct ScriptHandle
{
private:
	std::string m_filePath;

	std::string m_scriptName;

	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> m_interface;

	int32_t script_id = -1;

public:
	ScriptHandle() = default;

	ScriptHandle(
		std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> interface,
		std::string_view								   filePath,
		std::string_view								   scriptName);

	// RAII for unloading script
	~ScriptHandle();

	// Non-copyable
	ScriptHandle(const ScriptHandle& other) = delete;
	ScriptHandle& operator=(const ScriptHandle& other) = delete;

	// Allow move
	ScriptHandle(ScriptHandle&& other) noexcept;
	ScriptHandle& operator=(ScriptHandle&& other) noexcept;

	int32_t load();

	void
		run(const std::shared_ptr<DBus::Connection> connection,
			DBus::ThreadForCalling					threadForCalling = DBus::ThreadForCalling::DispatcherThread) const;

	void unload();
};
