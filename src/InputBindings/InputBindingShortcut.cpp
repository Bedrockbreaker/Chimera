#include "InputBindings/InputBindingShortcut.hpp"

#include <linux/input-event-codes.h>
#include <memory>

#include "InputBindings/InputBindingAny.hpp"
#include "InputBindings/InputBindingButton.hpp"
#include "InputSystem/Code.hpp" // DO NOT REMOVE
#include "InputSystem/IO.hpp"

InputBindingShortcut::InputBindingShortcut(
	const std::unordered_set<evdev::Code, std::hash<evdev::Code>>& keys, bool bStrict, bool bFuzzyModifiers)
{
	std::vector<std::shared_ptr<InputBinding>> bindings {};
	SuppressedKeys.reserve(keys.size());

	for (const evdev::Code& keyCode : keys)
	{
		SuppressedKeys.emplace_back(keyCode);

		if (!bFuzzyModifiers)
		{
			bindings.emplace_back(std::make_shared<InputBindingButton>(keyCode));
			RestrictedKeys.PressKey(keyCode);
			continue;
		}

		if (keyCode == evdev::Code { KEY_LEFTCTRL } || keyCode == evdev::Code { KEY_RIGHTCTRL })
		{
			bindings.emplace_back(
				std::make_shared<InputBindingAny>(InputBindingAny {
					{
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_LEFTCTRL } }),
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_RIGHTCTRL } }),
					 }
			  }));
			RestrictedKeys.PressKey(evdev::Code { KEY_LEFTCTRL });
			RestrictedKeys.PressKey(evdev::Code { KEY_RIGHTCTRL });
		}
		else if (keyCode == evdev::Code { KEY_LEFTSHIFT } || keyCode == evdev::Code { KEY_RIGHTSHIFT })
		{
			bindings.emplace_back(
				std::make_shared<InputBindingAny>(InputBindingAny {
					{
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_LEFTSHIFT } }),
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_RIGHTSHIFT } }),
					 }
			  }));
			RestrictedKeys.PressKey(evdev::Code { KEY_LEFTSHIFT });
			RestrictedKeys.PressKey(evdev::Code { KEY_RIGHTSHIFT });
		}
		else if (keyCode == evdev::Code { KEY_LEFTALT } || keyCode == evdev::Code { KEY_RIGHTALT })
		{
			bindings.emplace_back(
				std::make_shared<InputBindingAny>(InputBindingAny {
					{
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_LEFTALT } }),
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_RIGHTALT } }),
					 }
			  }));
			RestrictedKeys.PressKey(evdev::Code { KEY_LEFTALT });
			RestrictedKeys.PressKey(evdev::Code { KEY_RIGHTALT });
		}
		else if (keyCode == evdev::Code { KEY_LEFTMETA } || keyCode == evdev::Code { KEY_RIGHTMETA })
		{
			bindings.emplace_back(
				std::make_shared<InputBindingAny>(InputBindingAny {
					{
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_LEFTMETA } }),
						std::make_shared<InputBindingButton>(
							evdev::TypeCode { evdev::Type::key, evdev::Code { KEY_RIGHTMETA } }),
					 }
			  }));
			RestrictedKeys.PressKey(evdev::Code { KEY_LEFTMETA });
			RestrictedKeys.PressKey(evdev::Code { KEY_RIGHTMETA });
		}
		else
		{
			bindings.emplace_back(std::make_shared<InputBindingButton>(keyCode));
			RestrictedKeys.PressKey(keyCode);
		}
	}

	Shortcut = InputBindingAll { bindings };

	if (bStrict)
		RestrictedKeys = ~RestrictedKeys;
	else
		RestrictedKeys = KeyBitmask {};
}

void InputBindingShortcut::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	Shortcut.Process(event, input);

	InputBindingPhase allBindingsPhase = Shortcut.GetPhase();
	bool			  bRestrictedKeysSatisfied = !(input->GetAggregatedPhysicalKeymask() & RestrictedKeys);

	switch (GetPhase())
	{
		case InputBindingPhase::Waiting:
			if (bRestrictedKeysSatisfied)
			{
				if (allBindingsPhase == InputBindingPhase::Active)
				{
					SetShortcutSuppressed(true, input);
					SetPhase(InputBindingPhase::Active);
				}
				else if (allBindingsPhase == InputBindingPhase::Started)
				{
					SetPhase(InputBindingPhase::Started);
				}
			}
			break;
		case InputBindingPhase::Started:
			if (!bRestrictedKeysSatisfied || allBindingsPhase == InputBindingPhase::Waiting)
			{
				SetPhase(InputBindingPhase::Cancelled);
				SetPhase(InputBindingPhase::Waiting);
			}
			else if (bRestrictedKeysSatisfied && allBindingsPhase == InputBindingPhase::Active)
			{
				SetShortcutSuppressed(true, input);
				SetPhase(InputBindingPhase::Active);
			}
			break;
		case InputBindingPhase::Active:
			if (!bRestrictedKeysSatisfied || allBindingsPhase == InputBindingPhase::Waiting
				|| allBindingsPhase == InputBindingPhase::Started)
			{
				SetShortcutSuppressed(false, input);
				SetPhase(InputBindingPhase::Completed);

				if (bRestrictedKeysSatisfied && allBindingsPhase == InputBindingPhase::Started)
					SetPhase(InputBindingPhase::Started);
				else
					SetPhase(InputBindingPhase::Waiting);
			}
			break;
		case InputBindingPhase::Completed:
		case InputBindingPhase::Cancelled:
		case InputBindingPhase::LastEnum:
			// Should never happen
			break;
	}
}

void InputBindingShortcut::SetShortcutSuppressed(bool bSuppressed, std::shared_ptr<IO> input)
{
	for (evdev::Code keyCode : SuppressedKeys)
		input->SetSuppressPhysicalKey(keyCode, bSuppressed);
}
