#pragma once

#include <libevdevxx/evdevxx.hpp>

#include "InputBinding.hpp"

struct InputBindingConstant : public InputBinding
{
protected:
	InputBindingPhase Phase;

public:
	InputBindingConstant(InputBindingPhase phase) : Phase(phase) {}

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override {}

	InputBindingPhase GetPhase() override { return Phase; }
};
