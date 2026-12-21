#include "KWin/ScriptRunner.hpp"

#include <dbus-cxx.h>

#include "ActivateAndGetHoveredWindow.hpp"
#include "CloseActiveWindow.hpp"
#include "Core/Program.hpp"
#include "Core/ScriptHandle.hpp"
#include "GetActiveWindow.hpp"
#include "GetHoveredWindow.hpp"
#include "KWin/Template.hpp"
#include "KWin/Types.hpp"

void ScriptRunner::Initialize()
{
	KWinScriptingObject = Connection->create_object_proxy("org.kde.KWin", "/Scripting");
	KWinScriptingInterface = KWinScriptingObject->create_interface("org.kde.kwin.Scripting");
	KWinLoadScript = KWinScriptingInterface->create_method<int32_t(std::string, std::string)>("loadScript");
	KWinUnloadScript = KWinScriptingInterface->create_method<bool(std::string)>("unloadScript");
}

void ScriptRunner::GetActiveWindow(std::function<KWin::GetWindowT> callback)
{
	std::pair<std::filesystem::path, std::string> fileAndId = Template::CreateScript(GET_ACTIVE_WINDOW);
	ScriptHandle&								  handle = LoadScript(fileAndId.first, fileAndId.second);

	handle.Run(Connection, callback);
}

void ScriptRunner::GetHoveredWindow(std::function<KWin::GetWindowT> callback)
{
	std::pair<std::filesystem::path, std::string> fileAndId = Template::CreateScript(GET_HOVERED_WINDOW);
	ScriptHandle&								  handle = LoadScript(fileAndId.first, fileAndId.second);

	handle.Run(Connection, callback);
}

void ScriptRunner::ActivateAndGetHoveredWindow(std::function<KWin::GetWindowT> callback)
{
	std::pair<std::filesystem::path, std::string> fileAndId = Template::CreateScript(ACTIVATE_AND_GET_HOVERED_WINDOW);
	ScriptHandle&								  handle = LoadScript(fileAndId.first, fileAndId.second);

	handle.Run(Connection, callback);
}

void ScriptRunner::CloseActiveWindow(std::function<void()> callback)
{
	std::pair<std::filesystem::path, std::string> fileAndId = Template::CreateScript(CLOSE_ACTIVE_WINDOW);
	ScriptHandle&								  handle = LoadScript(fileAndId.first, fileAndId.second);

	handle.Run(Connection, callback);
}

ScriptHandle& ScriptRunner::LoadScript(std::filesystem::path file, std::string_view scriptId)
{
	int32_t firstUnusedIndex = -1;
	for (int32_t i = 0; i < ActiveScripts.size(); i++)
	{
		if (ActiveScripts[i].IsValid()) continue;
		firstUnusedIndex = i;
		break;
	}

	if (firstUnusedIndex == -1)
	{
		ActiveScripts.emplace_back(KWinLoadScript, KWinUnloadScript, file, scriptId);
		firstUnusedIndex = ActiveScripts.size() - 1;
	}
	else
	{
		ActiveScripts[firstUnusedIndex].Reuse(file, scriptId);
	}

	ScriptHandle& handle = ActiveScripts[firstUnusedIndex];

	int32_t kwinId = handle.Load();
	if (kwinId == -1) QuitImmediate(6, "Script failed to gain kwin id.");

	return handle;
}
