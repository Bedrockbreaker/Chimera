#pragma once

#include <dbus-cxx.h>
#include <filesystem>
#include <sigc++/functors/mem_fun.h>
#include <sigc++/functors/ptr_fun.h>
#include <sigc++/functors/slot.h>
#include <string>

#include "Core/Debug.hpp"

class ScriptHandle
{
private:
	std::filesystem::path FilePath;

	std::string Name;

	int32_t KWinId = -1;

	std::shared_ptr<DBus::MethodProxy<int32_t(std::string, std::string)>> KWinLoadScript;

	std::shared_ptr<DBus::MethodProxy<bool(std::string)>> KWinUnloadScript;

	std::shared_ptr<DBus::Object> ResponseSink;

public:
	ScriptHandle() = default;

	ScriptHandle(
		std::shared_ptr<DBus::MethodProxy<int32_t(std::string, std::string)>> kwinLoadScript,
		std::shared_ptr<DBus::MethodProxy<bool(std::string)>>				  kwinUnloadScript,
		const std::filesystem::path&										  filePath,
		std::string_view													  scriptName)
		: KWinLoadScript(kwinLoadScript),
		  KWinUnloadScript(kwinUnloadScript),
		  FilePath(filePath),
		  Name(scriptName) {};

	~ScriptHandle() { Unload(); }

	ScriptHandle(const ScriptHandle& other) = delete;

	ScriptHandle& operator=(const ScriptHandle& other) = delete;

	ScriptHandle(ScriptHandle&& other) noexcept
		: FilePath(std::move(other.FilePath)),
		  Name(std::move(other.Name)),
		  KWinId(other.KWinId),
		  KWinLoadScript(std::move(other.KWinLoadScript)),
		  KWinUnloadScript(std::move(other.KWinUnloadScript)),
		  ResponseSink(std::move(other.ResponseSink))
	{
		other.KWinId = -1;
	};

	ScriptHandle& operator=(ScriptHandle&& other) noexcept
	{
		FilePath = std::move(other.FilePath);
		Name = std::move(other.Name);
		KWinId = other.KWinId;
		KWinLoadScript = std::move(other.KWinLoadScript);
		KWinUnloadScript = std::move(other.KWinUnloadScript);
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

		if constexpr (sizeof...(ArgsT) > 0)
		{
			ResponseSink = connection->create_object("/bedrock/chimera/" + Name);

			auto ResponseHandler = [this, callback](ArgsT... args) -> void {
				this->Unload();
				return callback(args...);
			};
			ResponseSink->create_method<ReturnT(ArgsT...)>("bedrock.chimera.ValueAcceptor", "Value", ResponseHandler);
		}

		std::shared_ptr<DBus::ObjectProxy> script_proxy = connection->create_object_proxy(
			"org.kde.KWin", "/Scripting/Script" + std::to_string(KWinId), DBus::ThreadForCalling::DispatcherThread);
		(*(script_proxy->create_method<void(void)>("org.kde.kwin.Script", "run")))();

		if constexpr (sizeof...(ArgsT) == 0) Unload();
	}

	void Unload();
};
