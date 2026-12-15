#include "Core/IPC.hpp"

#include <dbus-cxx.h>

#include "Core/Program.hpp"

void IPC::StartServer()
{
	if (Connection->request_name("bedrock.chimera", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
		QuitImmediate(5, "Failed to create DBus server.");

	Runner.Initialize();
}
