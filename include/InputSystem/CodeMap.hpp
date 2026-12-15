#pragma once

#include <array>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>

#include "Core/Debug.hpp"

constexpr uint16_t CODE_MAX = SYN_MAX /* + KEY_MAX */ + REL_MAX /* + ABS_MAX */ + MSC_MAX /* + SW_MAX */ + LED_MAX
	+ SND_MAX /* + REP_MAX + FF_MAX + FF_STATUS_MAX */;

namespace TypeCodes
{
	static inline constexpr uint16_t GetMax(uint16_t type)
	{
		switch (type)
		{
			case EV_SYN:
				return SYN_MAX;
			case EV_KEY:
				return KEY_MAX;
			case EV_REL:
				return REL_MAX;
			// case EV_ABS:
			// 	return ABS_MAX;
			case EV_MSC:
				return MSC_MAX;
			// case EV_SW:
			// 	return SW_MAX;
			case EV_LED:
				return LED_MAX;
			case EV_SND:
				return SND_MAX;
			// case EV_REP:
			// 	return REP_MAX;
			// case EV_FF:
			// 	return FF_MAX;
			// case EV_FF_STATUS:
			// 	return FF_STATUS_MAX;
			default:
				return 0;
		}
	}
} //namespace TypeCodes

struct CodeMap
{
private:
	std::array<int32_t, CODE_MAX> Codes {};

public:
	inline constexpr void SetCode(evdev::TypeCode typeCode, int32_t state) { Codes[GetOffset(typeCode)] = state; }

	inline constexpr void SetCode(uint16_t type, uint16_t code, int32_t state)
	{
		Codes[GetOffset(type) + code] = state;
	}

	inline constexpr int32_t GetCode(evdev::TypeCode typeCode) const { return Codes[GetOffset(typeCode)]; }

	inline constexpr int32_t GetCode(uint16_t type, uint16_t code) const { return Codes[GetOffset(type) + code]; }

	// inline constexpr int32_t GetControlState() const
	// {
	// 	return Codes[GetOffset(EV_KEY) + KEY_LEFTCTRL] || Codes[GetOffset(EV_KEY) + KEY_RIGHTCTRL];
	// }

	// inline constexpr int32_t GetShiftState() const
	// {
	// 	return Codes[GetOffset(EV_KEY) + KEY_LEFTSHIFT] || Codes[GetOffset(EV_KEY) + KEY_RIGHTSHIFT];
	// }

	// inline constexpr int32_t GetAltState() const
	// {
	// 	return Codes[GetOffset(EV_KEY) + KEY_LEFTALT] || Codes[GetOffset(EV_KEY) + KEY_RIGHTALT];
	// }

	// inline constexpr int32_t GetMetaState() const
	// {
	// 	return Codes[GetOffset(EV_KEY) + KEY_LEFTMETA] || Codes[GetOffset(EV_KEY) + KEY_RIGHTMETA];
	// }

	inline constexpr int32_t& operator[](evdev::TypeCode typeCode) { return Codes[GetOffset(typeCode)]; }

	inline constexpr int32_t operator[](evdev::TypeCode typeCode) const { return Codes[GetOffset(typeCode)]; }

	inline constexpr int32_t& operator[](uint16_t type, uint16_t code) { return Codes[GetOffset(type) + code]; }

	inline constexpr int32_t operator[](uint16_t type, uint16_t code) const { return Codes[GetOffset(type) + code]; }

private:
	inline constexpr uint16_t GetOffset(evdev::TypeCode typeCode) const
	{
		return GetOffset(typeCode.type) + static_cast<uint16_t>(typeCode.code);
	}

	inline constexpr uint16_t GetOffset(evdev::Type type) const { return GetOffset(static_cast<uint16_t>(type)); }

	inline constexpr uint16_t GetOffset(uint16_t type) const
	{
		switch (type)
		{
			case EV_SYN:
				return 0;
			// case EV_KEY:
			// 	return SYN_MAX;
			case EV_REL:
				return SYN_MAX /* + KEY_MAX */;
			// case EV_ABS:
			// 	return SYN_MAX + KEY_MAX + REL_MAX;
			case EV_MSC:
				return SYN_MAX /* + KEY_MAX */ + REL_MAX /* + ABS_MAX */;
			// case EV_SW:
			// 	return SYN_MAX + KEY_MAX + REL_MAX + ABS_MAX + MSC_MAX;
			case EV_LED:
				return SYN_MAX /* + KEY_MAX */ + REL_MAX /* + ABS_MAX */ + MSC_MAX /* + SW_MAX */;
			case EV_SND:
				return SYN_MAX /* + KEY_MAX */ + REL_MAX /* + ABS_MAX */ + MSC_MAX /* + SW_MAX */ + LED_MAX;
			// case EV_REP:
			// 	return SYN_MAX + KEY_MAX + REL_MAX + ABS_MAX + MSC_MAX + SW_MAX + LED_MAX + SND_MAX;
			// case EV_FF:
			// 	return SYN_MAX + KEY_MAX + REL_MAX + ABS_MAX + MSC_MAX + SW_MAX + LED_MAX + SND_MAX + REP_MAX;
			// case EV_FF_STATUS:
			// 	return SYN_MAX + KEY_MAX + REL_MAX + ABS_MAX + MSC_MAX + SW_MAX + LED_MAX + SND_MAX + REP_MAX + FF_MAX;
			default:
				ASSERT(false, "Attempted to access unsupported event type");
				return 0;
		}
	}
};
