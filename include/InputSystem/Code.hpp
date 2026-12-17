#pragma once

#include <libevdevxx/evdevxx.hpp>

namespace evdev
{
	inline bool operator==(const evdev::TypeCode lhs, const evdev::TypeCode rhs)
	{
		return lhs.type == rhs.type && lhs.code == rhs.code;
	}
} //namespace evdev

namespace std
{
	template <>
	struct hash<evdev::Code>
	{
		constexpr uint64_t operator()(const evdev::Code code) const noexcept { return code; }
	};

	template <>
	struct hash<evdev::Type>
	{
		constexpr uint64_t operator()(const evdev::Type type) const noexcept { return type; }
	};

	template <>
	struct hash<evdev::TypeCode>
	{
		constexpr uint64_t operator()(const evdev::TypeCode typeCode) const noexcept
		{
			return KEY_MAX * hash<evdev::Code> {}(typeCode.code) + hash<evdev::Type> {}(typeCode.type);
		}
	};
} //namespace std
