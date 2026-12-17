#pragma once

#include <initializer_list>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>

#include "InputSystem/CodeMap.hpp"

struct TypeCodeMask
{
private:
	/// The underlying bitset
	std::array<uint64_t, (KEY_MAX + CODE_MAX) / 64 + 1> Masks {};

public:
	constexpr TypeCodeMask() {}

	constexpr TypeCodeMask(std::initializer_list<evdev::TypeCode> typeCodes)
	{
		for (evdev::TypeCode typeCode : typeCodes)
			FlagTypeCode(typeCode);
	}

	/// Returns true if the typecode is suppressed
	inline constexpr bool Get(evdev::TypeCode typeCode) const
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(typeCode);
		return Masks[maskAndIndex.first] & (1ULL << maskAndIndex.second);
	}

	/// Sets the key state to pressed
	inline constexpr void FlagTypeCode(evdev::TypeCode typeCode)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(typeCode);
		Masks[maskAndIndex.first] |= (1ULL << maskAndIndex.second);
	}

	/// Sets the key state to released
	inline constexpr void ClearTypeCode(evdev::TypeCode typeCode)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(typeCode);
		Masks[maskAndIndex.first] &= ~(1ULL << maskAndIndex.second);
	}

	inline constexpr void SetTypeCode(evdev::TypeCode typeCode, bool bSuppressed)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(typeCode);
		Masks[maskAndIndex.first] = (Masks[maskAndIndex.first] & ~(1ULL << maskAndIndex.second))
			| (static_cast<uint64_t>(bSuppressed) << maskAndIndex.second);
	}

	inline constexpr bool IsAnyFlagged() const
	{
		for (uint64_t mask : Masks)
			if (mask > 0) return true;
		return false;
	}

	inline constexpr friend TypeCodeMask operator|(const TypeCodeMask& lhs, const TypeCodeMask& rhs)
	{
		TypeCodeMask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = lhs.Masks[i] | rhs.Masks[i];
		return result;
	}

	inline constexpr friend TypeCodeMask operator&(const TypeCodeMask& lhs, const TypeCodeMask& rhs)
	{
		TypeCodeMask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = lhs.Masks[i] & rhs.Masks[i];
		return result;
	}

	inline constexpr friend TypeCodeMask operator~(const TypeCodeMask& lhs)
	{
		TypeCodeMask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = ~lhs.Masks[i];
		return result;
	}

	inline constexpr operator bool() const { return IsAnyFlagged(); }

private:
	/// Returns the mask index and bit index of the typecode
	inline constexpr std::pair<uint8_t, uint8_t> GetMaskAndIndex(evdev::TypeCode typeCode) const
	{
		uint16_t index = GetBitOffset(typeCode);
		return { index / 64, index % 64 };
	}

	inline constexpr uint16_t GetBitOffset(evdev::TypeCode typeCode) const
	{
		return GetBitOffset(typeCode.type) + static_cast<uint16_t>(typeCode.code);
	}

	inline constexpr uint16_t GetBitOffset(evdev::Type type) const { return GetBitOffset(static_cast<uint16_t>(type)); }

	inline constexpr uint16_t GetBitOffset(uint16_t type) const
	{
		switch (type)
		{
			case EV_SYN:
				return 0;
			case EV_KEY:
				return SYN_MAX;
			case EV_REL:
				return SYN_MAX + KEY_MAX;
			// case EV_ABS:
			// 	return SYN_MAX + KEY_MAX + REL_MAX;
			case EV_MSC:
				return SYN_MAX + KEY_MAX + REL_MAX /* + ABS_MAX */;
			// case EV_SW:
			// 	return SYN_MAX + KEY_MAX + REL_MAX + ABS_MAX + MSC_MAX;
			case EV_LED:
				return SYN_MAX + KEY_MAX + REL_MAX /* + ABS_MAX */ + MSC_MAX /* + SW_MAX */;
			case EV_SND:
				return SYN_MAX + KEY_MAX + REL_MAX /* + ABS_MAX */ + MSC_MAX /* + SW_MAX */ + LED_MAX;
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
