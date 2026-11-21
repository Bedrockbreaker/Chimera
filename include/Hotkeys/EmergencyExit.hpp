#pragma once

#include "Hotkey.hpp"
#include <linux/input-event-codes.h>

struct EmergencyExit : public Hotkey
{
public:
	EmergencyExit() : Hotkey("Emergency Exit", evdev::Code { KEY_ESC }) {}

	bool virtual Activate() override;
};
