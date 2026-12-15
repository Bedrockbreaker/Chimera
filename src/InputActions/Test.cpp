#include "InputActions/Test.hpp"

#include <iostream>

#include "InputBindings/InputBinding.hpp"

void Test::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Completed, std::bind(&Test::Execute, this));
}

void Test::Execute()
{
	std::println(std::cout, "Test");

	// Input->WriteKeyUpDown(evdev::Code { KEY_ENTER });
	// Input->FlushOutput();
}
