#include "InputActions/EmergencyExit.hpp"

#include <chrono>
#include <functional>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>
#include <thread>

#include "Core/Program.hpp"
#include "InputBindings/InputBinding.hpp"

void EmergencyExit::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&EmergencyExit::Execute, this));
}

void EmergencyExit::Execute()
{
	ASSERT(Input != nullptr);

	std::println(std::cout, "Quitting due to emergency exit...");

	evdev::Code capslock { KEY_CAPSLOCK };

	if (Input->ReadOtherCode(evdev::TypeCode { evdev::Type::led, evdev::Code { LED_CAPSL } }))
		Input->WriteKeyUpDown(capslock);

	for (int i = 0; i < 3; i++)
	{
		Input->WriteKeyUpDown(capslock);
		Input->FlushOutput();

		std::this_thread::sleep_for(std::chrono::milliseconds { 200 });

		Input->WriteKeyUpDown(capslock);
		Input->FlushOutput();

		std::this_thread::sleep_for(std::chrono::milliseconds { 200 });
	}

	Program::Instance.Quit(1, "Emergency Exit");
}
