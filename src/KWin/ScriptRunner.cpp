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
#include "KWinScriptingProxy.h"

void ScriptRunner::Initialize()
{
	KWinScriptingObject = KWin::KWinScriptingProxy::create(Connection);
	KWinScriptingInterface = KWinScriptingObject->getorg_kde_kwin_ScriptingInterface();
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
		ActiveScripts.emplace_back(KWinScriptingInterface, file, scriptId);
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
