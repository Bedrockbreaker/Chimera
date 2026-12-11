#pragma once

#include <initializer_list>
#include <libevdevxx/evdevxx.hpp>
#include <linux/input-event-codes.h>

/// A bitset of keys
struct KeyBitmask
{
private:
	/// The underlying bitset
	std::array<uint64_t, KEY_MAX / 64 + 1> Masks {};

public:
	constexpr KeyBitmask() {}

	constexpr KeyBitmask(std::initializer_list<evdev::Code> keys)
	{
		for (evdev::Code key : keys)
			PressKey(key);
	}

	/// Returns true if the key is pressed
	inline constexpr bool GetKey(evdev::Code key) const
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(key);
		return Masks[maskAndIndex.first] & (1ULL << maskAndIndex.second);
	}

	/// Sets the key state to pressed
	inline constexpr void PressKey(evdev::Code key)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(key);
		Masks[maskAndIndex.first] |= (1ULL << maskAndIndex.second);
	}

	/// Sets the key state to released
	inline constexpr void ReleaseKey(evdev::Code key)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(key);
		Masks[maskAndIndex.first] &= ~(1ULL << maskAndIndex.second);
	}

	inline constexpr void SetKey(evdev::Code key, bool bState)
	{
		std::pair<uint8_t, uint8_t> maskAndIndex = GetMaskAndIndex(key);
		Masks[maskAndIndex.first] = (Masks[maskAndIndex.first] & ~(1ULL << maskAndIndex.second))
			| (static_cast<uint64_t>(bState) << maskAndIndex.second);
	}

	inline constexpr bool IsAnyPressed() const
	{
		for (uint64_t mask : Masks)
			if (mask > 0) return true;
		return false;
	}

	inline constexpr friend KeyBitmask operator|(const KeyBitmask& lhs, const KeyBitmask& rhs)
	{
		KeyBitmask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = lhs.Masks[i] | rhs.Masks[i];
		return result;
	}

	inline constexpr friend KeyBitmask operator&(const KeyBitmask& lhs, const KeyBitmask& rhs)
	{
		KeyBitmask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = lhs.Masks[i] & rhs.Masks[i];
		return result;
	}

	inline constexpr friend KeyBitmask operator~(const KeyBitmask& lhs)
	{
		KeyBitmask result {};
		for (uint8_t i = 0; i < lhs.Masks.size(); i++)
			result.Masks[i] = ~lhs.Masks[i];
		return result;
	}

	inline constexpr operator bool() const { return IsAnyPressed(); }

private:
	/// Returns the mask index and bit index of the key
	inline constexpr std::pair<uint8_t, uint8_t> GetMaskAndIndex(uint16_t key) const { return { key / 64, key % 64 }; }
};
