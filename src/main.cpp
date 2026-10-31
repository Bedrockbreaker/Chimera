#include <chrono>
#include <dbus-cxx.h>
#include <iostream>

#include "generated/dbus/KWinScriptingProxy.h"
#include "org_kde_kwin_ScriptingProxy.h"
#include "ScriptHandle.hpp"

int32_t foobar(const std::string& arg)
{
	return 42;
}

int main()
{
	std::shared_ptr<DBus::Dispatcher> dispatcher = DBus::StandaloneDispatcher::create();
	std::shared_ptr<DBus::Connection> connection = dispatcher->create_connection(DBus::BusType::SESSION);

	if (connection->request_name("bedrock.chimera", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
	{
		std::cerr << "Failed to acquire bus name.\n";
		return 1;
	}

	std::shared_ptr<DBus::Object> root = connection->create_object("/", DBus::ThreadForCalling::DispatcherThread);
	root->create_method<int32_t(std::string)>("bedrock.chimera.scripting", "return", sigc::ptr_fun(foobar));

	std::shared_ptr<KWin::KWinScriptingProxy>		   proxy = KWin::KWinScriptingProxy::create(connection);
	std::shared_ptr<KWin::org_kde_kwin_ScriptingProxy> interface = proxy->getorg_kde_kwin_ScriptingInterface();

	ScriptHandle script = { interface,
							"/home/bedrock/Projects/Chimera/src/kwin_scripts/test.js",
							"bedrock_chimera_test" };

	try
	{
		std::chrono::time_point start = std::chrono::high_resolution_clock::now();
		constexpr int			iterations = 1'000'0;

		for (int i = 0; i < iterations; i++)
		{
			int32_t script_id = script.load();

			if (script_id < 0)
			{
				std::cerr << "Failed to load script\n";
				return 1;
			}

			std::shared_ptr<DBus::ObjectProxy> script_proxy = connection->create_object_proxy(
				"org.kde.KWin",
				"/Scripting/Script" + std::to_string(script_id),
				DBus::ThreadForCalling::DispatcherThread);

			DBus::MethodProxy<void(void)>& run_script =
				*(script_proxy->create_method<void(void)>("org.kde.kwin.Script", "run"));

			run_script();

			script.unload();
		}

		std::chrono::duration<double, std::milli> elapsed = std::chrono::high_resolution_clock::now() - start;
		std::cout << "Time: " << elapsed.count() / iterations << "ms\n";
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}
