#include "ScriptHandle.hpp"

ScriptHandle::ScriptHandle(
	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> interface,
	const std::string&								   filePath,
	const std::string&								   scriptName)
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
}

ScriptHandle& ScriptHandle::operator=(ScriptHandle&& other) noexcept
{
	m_interface = std::move(other.m_interface);
	m_filePath = std::move(other.m_filePath);
	m_scriptName = std::move(other.m_scriptName);
	return *this;
}

int32_t ScriptHandle::load()
{
	int32_t script_id = m_interface->loadScript(m_filePath, m_scriptName);
	if (script_id > 0) m_loaded = true;
	return script_id;
}

void ScriptHandle::unload()
{
	if (m_loaded) m_interface->unloadScript(m_scriptName);
	m_loaded = false;
}
