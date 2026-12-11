#pragma once

#include <libevdevxx/Code.hpp>

namespace std
{
	template <>
	struct hash<evdev::Code>
	{
		uint64_t operator()(const evdev::Code& code) const { return code; }
	};
} //namespace std
