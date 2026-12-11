#include "IPC.hpp"

#include <dbus-cxx.h>
#include <iostream>

#include "Program.hpp"

using NotifySignature = uint32_t(
	std::string							 app_name,
	uint32_t							 replaces_id,
	std::string							 app_icon,
	std::string							 summary,
	std::string							 description,
	std::vector<std::string>			 actions,
	std::map<std::string, DBus::Variant> hints,
	int32_t								 expire_timeout);

IPC::IPC()
{
	Dispatcher = DBus::StandaloneDispatcher::create();
	Connection = Dispatcher->create_connection(DBus::BusType::SESSION);
}

IPC::~IPC()
{
	//
}

void IPC::StartServer()
{
	if (Connection->request_name("bedrock.chimera", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
		QuitImmediate(5, "Failed to create DBus server.");

	std::shared_ptr<DBus::ObjectProxy> freedesktopNotifications =
		Connection->create_object_proxy("org.freedesktop.Notifications", "/org/freedesktop/Notifications");

	DBus::MethodProxy<NotifySignature>& notify =
		*(freedesktopNotifications->create_method<NotifySignature>("org.freedesktop.Notifications", "Notify"));

	uint32_t notificationId = notify(
		"Chimera",
		0,
		"file:///home/bedrock/Projects/Chimera/assets/Chimera.svg",
		"my summary",
		"my description",
		{},
		{},
		5000);

	std::println(std::cout, "Sent notification with returned id of {}", notificationId);
}
