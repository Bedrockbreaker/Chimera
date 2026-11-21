#pragma once

#include <libevdevxx/Code.hpp>
#include <string>

struct Hotkey
{
public:
	std::string Name;

	evdev::Code Key;

public:
	Hotkey(std::string_view name, evdev::Code key) : Name(name), Key(key) {}

	virtual ~Hotkey() = default;

	void virtual Initialize() {}

	bool virtual Activate() = 0;

	// TODO: Modifiers
	// TODO: Up/down conditions
	// TODO: Key repeat
	// TODO: Chords
	// TODO: Hotstrings
};
