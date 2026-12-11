#pragma once

#include <cstdint>
#include <linux/input.h>

struct InputEvent
{
public:
	timeval timestamp;

	uint16_t type;

	uint16_t code;

	int32_t value;

	int32_t deviceId;
};
