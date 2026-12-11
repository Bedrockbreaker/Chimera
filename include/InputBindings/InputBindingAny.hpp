#pragma once

#include <memory>

#include "InputBinding.hpp"
#include "InputSystem/InputEvent.hpp"

struct InputBindingAny : public InputBinding
{
protected:
	std::vector<std::shared_ptr<InputBinding>> Bindings {};

	std::array<int32_t, static_cast<uint8_t>(InputBindingPhase::Completed) + 1> ChildPhaseCounts {};

public:
	constexpr InputBindingAny(const std::vector<std::shared_ptr<InputBinding>>& bindings) : Bindings(bindings) {}

	constexpr InputBindingAny(std::initializer_list<std::shared_ptr<InputBinding>> bindings) : Bindings(bindings) {}

	void Process(const InputEvent& event, std::shared_ptr<IO> input) override;
};
