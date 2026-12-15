#pragma once

#include "InputSystem/CodeMap.hpp"
#include "InputSystem/KeyBitmask.hpp"

struct DeviceState
{
private:
	KeyBitmask Keys {};

	CodeMap OtherCodes {};

public:
	constexpr DeviceState() {}

	inline constexpr KeyBitmask& GetKeys() { return Keys; }

	inline constexpr const KeyBitmask& GetKeys() const { return Keys; }

	inline constexpr CodeMap& GetOtherCodes() { return OtherCodes; }

	inline constexpr const CodeMap& GetOtherCodes() const { return OtherCodes; }

	inline constexpr int32_t GetCode(evdev::TypeCode typeCode) const
	{
		if (typeCode.type == evdev::Type::key)
			return Keys.GetKey(typeCode.code);
		else
			return OtherCodes[typeCode];
	}

	inline constexpr void SetCode(evdev::TypeCode typeCode, int32_t state)
	{
		if (typeCode.type == evdev::Type::key)
			Keys.SetKey(typeCode.code, static_cast<bool>(state));
		else
			OtherCodes[typeCode] = state;
	}
};
