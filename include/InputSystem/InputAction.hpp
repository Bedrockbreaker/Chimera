#pragma once

#include <libevdevxx/evdevxx.hpp>
#include <memory>
#include <string>
#include <vector>

#include "Core/IPC.hpp"
#include "InputSystem/InputEvent.hpp"
#include "InputSystem/IO.hpp"

class InputProcessor;
class ReadOnlyPhysicalState;
class OutputState;
struct InputBinding;

class InputAction
{
protected:
	std::string ConfigName;

	std::shared_ptr<InputBinding> Binding;

	std::shared_ptr<IO> Input;

	std::shared_ptr<IPC> Comms;

public:
	constexpr InputAction(const std::string_view name, InputBinding& binding, IO& input, IPC& ipc)
		: ConfigName(name),
		  Binding(std::shared_ptr<InputBinding>(&binding)),
		  Input(std::shared_ptr<IO>(&input)),
		  Comms(std::shared_ptr<IPC>(&ipc))
	{
	}

	virtual ~InputAction() = default;

	std::string_view GetName() const { return ConfigName; }

	virtual void UseConfig(const std::vector<std::pair<std::string, std::string>>& hotkeyConfigs) {}

	virtual void Initialize() {}

	virtual void Process(const InputEvent& event);

	virtual void Execute() = 0;

	virtual void Deinitialize() {}

	// TODO: Modifiers (including left/right differentiators)
	// TODO: Up/down conditions
	// TODO: Length of hold
	// TODO: Double/triple/etc. tap
	// TODO: Device-specific hotkeys
	// TODO: Active-if conditions
	// TODO: Hotstrings
	// TODO: Chords

	// KAMO: Each "normal" hotkey is triggered solely by the active set of keys being pressed.
	// When the combination is triggered, all returned codes are consumed.
	// The hotkey is triggered by keydown. If keyup is needed,

	// KAMO: Each chorded hotkey/hotstring maintains its own state machine
	// When it is triggered, it responds with the number of previous events to consume
	// The owning class holds a queue of events (limited to some max size), probably implemented as a ring buffer
	// When an event is consumed, it is removed from the queue (pointer is pushed back, values are zeroed)
	// Triggering is a 2-stage process: the hotkey raises a flag, and then the owning class consumes the event, actually
	// triggering the hotkey. This prevents simultaneous hotkeys from conflicting with each other.
	// To do this, hotkeys cannot maintain a persistent state machine that is incrementally updated as events are
	// produced. Instead, the hotkeys need to reevaluate their entire state machine from the start each time an event
	// is produced, and then consume the event if the hotkey is triggered. To keep this fast, the size of ring buffer
	// should be kept small. Hotstrings might need to have their own ring buffer, since they're longer than just a few
	// events.
};
