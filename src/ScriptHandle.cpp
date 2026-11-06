#include <string_view>

#include "ScriptHandle.hpp"

ScriptHandle::ScriptHandle(
	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> interface,
	std::string_view								   filePath,
	std::string_view								   scriptName)
	: m_interface(interface),
	  m_filePath(filePath),
	  m_scriptName(scriptName)
{
}

ScriptHandle::~ScriptHandle()
{
	unload();
}

ScriptHandle::ScriptHandle(ScriptHandle&& other) noexcept
	: m_interface(std::move(other.m_interface)),
	  m_filePath(std::move(other.m_filePath)),
	  m_scriptName(std::move(other.m_scriptName))
{
	other.script_id = -1;
}

ScriptHandle& ScriptHandle::operator=(ScriptHandle&& other) noexcept
{
	m_interface = std::move(other.m_interface);
	m_filePath = std::move(other.m_filePath);
	m_scriptName = std::move(other.m_scriptName);
	script_id = other.script_id;
	other.script_id = -1;
	return *this;
}

int32_t ScriptHandle::load()
{
	script_id = m_interface->loadScript(m_filePath, m_scriptName);
	return script_id;
}

void ScriptHandle::run(
	const std::shared_ptr<DBus::Connection> connection, DBus::ThreadForCalling threadForCalling) const
{
	if (script_id < 0) throw std::runtime_error("Attempted to run unloaded script");

	std::shared_ptr<DBus::ObjectProxy> script_proxy = connection->create_object_proxy(
		"org.kde.KWin", "/Scripting/Script" + std::to_string(script_id), threadForCalling);

	(*(script_proxy->create_method<void(void)>("org.kde.kwin.Script", "run")))();
}

void ScriptHandle::unload()
{
	if (script_id > 0) m_interface->unloadScript(m_scriptName);
	script_id = -1;
}
