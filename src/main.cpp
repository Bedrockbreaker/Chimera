#include <chrono>
#include <dbus-cxx.h>
#include <iostream>
#include <thread>

double add(double a, double b)
{
	std::cout << "adding " << a << " and " << b << std::endl;
	return a + b;
}

int run_server()
{
	std::shared_ptr<DBus::Dispatcher> dispatcher = DBus::StandaloneDispatcher::create();
	std::shared_ptr<DBus::Connection> connection = dispatcher->create_connection(DBus::BusType::SESSION);

	if (connection->request_name("chimera.server", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
	{
		return 1;
	}

	std::shared_ptr<DBus::Object> myObject =
		connection->create_object("/chimera/example", DBus::ThreadForCalling::DispatcherThread);

	myObject->create_method<double(double, double)>("chimera.add", "add", sigc::ptr_fun(add));

	std::this_thread::sleep_for(std::chrono::seconds(10));

	return 0;
}

int run_client()
{
	std::shared_ptr<DBus::Dispatcher> dispatcher = DBus::StandaloneDispatcher::create();
	std::shared_ptr<DBus::Connection> connection = dispatcher->create_connection(DBus::BusType::SESSION);

	std::shared_ptr<DBus::ObjectProxy> myObject = connection->create_object_proxy("chimera.server", "/chimera/example");

	DBus::MethodProxy<double(double, double)>& add_proxy =
		*(myObject->create_method<double(double, double)>("chimera.add", "add"));

	double result;
	result = add_proxy(1.0f, 2.0f);

	std::cout << result << std::endl;

	return 0;
}

int main(int argc, char** argv)
{
	if (argc != 2) return 1;

	std::string_view serverTag = "server";
	if (argv[1] == serverTag)
	{
		return run_server();
	}
	else
	{
		return run_client();
	}
}
