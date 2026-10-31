#pragma once

#include <string>

#include "org_kde_kwin_ScriptingProxy.h"

struct ScriptHandle
{
private:
	std::string m_filePath;

	std::string m_scriptName;

	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> m_interface;

	bool m_loaded = false;

public:
	ScriptHandle(
		std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> interface,
		const std::string&								   filePath,
		const std::string&								   scriptName);

	// RAII for unloading script
	~ScriptHandle();

	// Non-copyable
	ScriptHandle(const ScriptHandle& other) = delete;
	ScriptHandle& operator=(const ScriptHandle& other) = delete;

	// Allow move
	ScriptHandle(ScriptHandle&& other) noexcept;
	ScriptHandle& operator=(ScriptHandle&& other) noexcept;

	int32_t load();

	void unload();
};
