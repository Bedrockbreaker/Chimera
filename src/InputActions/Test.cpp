#include "InputActions/Test.hpp"

#include <iostream>

#include "InputBindings/InputBinding.hpp"

void Test::Initialize()
{
	Binding->AddCallback(InputBindingPhase::Active, std::bind(&Test::Execute, this));
}

void Test::Execute()
{
	Comms->GetScriptRunner().GetHoveredWindow(sigc::mem_fun(*this, &Test::OnGetHoveredWindow));
}

void Test::OnGetHoveredWindow(
	int32_t		cursorX,
	int32_t		cursorY,
	std::string windowId,
	int32_t		windowX,
	int32_t		windowY,
	int32_t		windowWidth,
	int32_t		windowHeight,
	std::string resourceClass)
{
	std::println(
		std::cout,
		"Hovered Window:\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}\n  {}",
		cursorX,
		cursorY,
		windowId,
		windowX,
		windowY,
		windowWidth,
		windowHeight,
		resourceClass);
}
