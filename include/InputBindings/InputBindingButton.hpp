#pragma once

#include <libevdevxx/evdevxx.hpp>

#include "InputBinding.hpp"

struct InputBindingButton : public InputBinding
{
protected:
	evdev::TypeCode TypeCode;

	int32_t Threshold = 0;

	bool bPressed = false;

public:
	InputBindingButton(evdev::TypeCode typeCode, int32_t threshold = 0) : TypeCode(typeCode), Threshold(threshold) {}

	InputBindingButton(evdev::Code keyCode, int32_t threshold = 0)
		: InputBindingButton(evdev::TypeCode { evdev::Type::key, keyCode }, threshold)
	{
	}

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override;
};
