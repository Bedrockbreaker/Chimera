#include "Hotkeys/EmergencyExit.hpp"

#include "Program.hpp"

bool EmergencyExit::Activate()
{
	Program::Instance.Quit(1, "Emergency Exit");

	return true;
}
