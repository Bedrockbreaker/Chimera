#pragma once

#include <libevdevxx/evdevxx.hpp>
#include <unordered_set>

#include "InputBindings/InputBinding.hpp"
#include "InputBindings/InputBindingAll.hpp"
#include "InputSystem/KeyBitmask.hpp"

struct InputBindingShortcut : public InputBinding
{
protected:
	InputBindingAll Shortcut {};

	KeyBitmask RestrictedKeys {};

	std::vector<evdev::Code> SuppressedKeys;

public:
	InputBindingShortcut(const std::unordered_set<evdev::Code>& keys, bool strict = true, bool fuzzyModifiers = true);

	InputBindingShortcut(
		InputBindingAll&& shortcut, KeyBitmask&& restrictedKeys, const std::vector<evdev::Code>& suppressedKeys)
		: Shortcut(std::move(shortcut)),
		  RestrictedKeys(std::move(restrictedKeys)),
		  SuppressedKeys(suppressedKeys) {};

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override;

private:
	void SetShortcutSuppressed(bool bSuppressed, std::shared_ptr<IO> input);
};
