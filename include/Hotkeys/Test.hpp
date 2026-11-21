#pragma once

#include "Hotkey.hpp"
#include <linux/input-event-codes.h>

struct Test : public Hotkey
{
public:
	Test() : Hotkey("Test", evdev::Code { KEY_G }) {}

	bool virtual Activate() override;
};
