#pragma once

#include <dbus-cxx.h>
#include <filesystem>
#include <sigc++/functors/mem_fun.h>
#include <sigc++/functors/ptr_fun.h>
#include <sigc++/functors/slot.h>
#include <string>

#include "Core/Debug.hpp"
#include "org_kde_kwin_ScriptingProxy.h"

class ScriptHandle
{
private:
	std::filesystem::path FilePath;

	std::string Name;

	int32_t KWinId = -1;

	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> KWinScriptingInterface;

	std::shared_ptr<DBus::Object> ResponseSink;

public:
	ScriptHandle() = default;

	ScriptHandle(
		std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> kwinScriptingObject,
		const std::filesystem::path&					   filePath,
		std::string_view								   scriptName)
		: KWinScriptingInterface(kwinScriptingObject),
		  FilePath(filePath),
		  Name(scriptName) {};

	~ScriptHandle() { Unload(); }

	ScriptHandle(const ScriptHandle& other) = delete;

	ScriptHandle& operator=(const ScriptHandle& other) = delete;

	ScriptHandle(ScriptHandle&& other) noexcept
		: FilePath(std::move(other.FilePath)),
		  Name(std::move(other.Name)),
		  KWinId(other.KWinId),
		  KWinScriptingInterface(std::move(other.KWinScriptingInterface)),
		  ResponseSink(std::move(other.ResponseSink))
	{
		other.KWinId = -1;
	};

	ScriptHandle& operator=(ScriptHandle&& other) noexcept
	{
		FilePath = std::move(other.FilePath);
		Name = std::move(other.Name);
		KWinId = other.KWinId;
		KWinScriptingInterface = std::move(other.KWinScriptingInterface);
		ResponseSink = std::move(ResponseSink);

		other.KWinId = -1;

		return *this;
	};

	void Reuse(const std::filesystem::path& filePath, std::string_view scriptName)
	{
		Unload();
		FilePath = filePath;
		Name = scriptName;
	}

	bool IsValid() const { return KWinId > -1; }

	[[nodiscard("Check for -1, which indicates the script was unable to load.")]]
	int32_t Load();

	template <typename ReturnT, typename... ArgsT>
	void Run(const std::shared_ptr<DBus::Connection> connection, std::function<ReturnT(ArgsT...)> callback)
	{
		ASSERT(KWinId >= 0, "Attempted to run unloaded script");
		ASSERT(ResponseSink == nullptr, "Attempted to run script twice.");

		ResponseSink = connection->create_object("/bedrock/chimera/" + Name);

		// ResponseSink->create_method<void(ArgsT...)>(
		// 	"bedrock.chimera.ValueAcceptor",
		// 	"Value",
		// 	sigc::ptr_fun<void, ArgsT...>(std::bind<void, ArgsT...>(&ScriptHandle::HandleResponse, this, callback)));

		// auto foo = sigc::slot<void, std::function<ReturnT(ArgsT...)>, ArgsT...> { &ScriptHandle::HandleResponse,
		// 																		  this,
		// 																		  callback };
		// ResponseSink->create_method("bedrock.chimera.ValueAcceptor", "Value", foo);

		auto foo = [this, callback](ArgsT... args) -> void {
			callback(args...);
			this->Unload();
		};
		ResponseSink->create_method<void(ArgsT...)>("bedrock.chimera.ValueAcceptor", "Value", foo);

		// ResponseSink->create_method(
		// 	"bedrock.chimera.ValueAcceptor", "Value", sigc::mem_fun<void, ArgsT...>(*this,
		// &ScriptHandle::HandleResponse));

		std::shared_ptr<DBus::ObjectProxy> script_proxy = connection->create_object_proxy(
			"org.kde.KWin", "/Scripting/Script" + std::to_string(KWinId), DBus::ThreadForCalling::DispatcherThread);
		(*(script_proxy->create_method<void(void)>("org.kde.kwin.Script", "run")))();
	}

	void Unload();

private:
	template <typename ReturnT, typename... ArgsT>
	void HandleResponse(std::function<ReturnT(ArgsT...)> callback, ArgsT... args)
	{
		callback(args...);
		Unload();
	}
};
