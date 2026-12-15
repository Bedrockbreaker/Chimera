#include "Core/ScriptHandle.hpp"

#include <dbus-cxx.h>
#include <sigc++/functors/ptr_fun.h>

#include "Core/Debug.hpp"

int32_t ScriptHandle::Load()
{
	ASSERT(KWinId == -1, "Attempted to load already-loaded script.");

	KWinId = KWinScriptingInterface->loadScript(FilePath, Name);
	return KWinId;
}

void ScriptHandle::Unload()
{
	if (KWinId >= 0)
	{
		if (ResponseSink != nullptr)
		{
			std::weak_ptr<DBus::Connection> connectionWeak = ResponseSink->connection();
			if (!connectionWeak.expired())
			{
				std::shared_ptr<DBus::Connection> connection = connectionWeak.lock();
				connection->unregister_object("/bedrock/chimera/" + Name);
			}

			ResponseSink.reset();
		}

		KWinScriptingInterface->unloadScript(Name);
	}

	KWinId = -1;
}
