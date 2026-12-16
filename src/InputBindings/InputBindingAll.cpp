#include "InputBindings/InputBindingAll.hpp"
#include "InputBindings/InputBinding.hpp"

void InputBindingAll::Process(const InputEvent& event, std::shared_ptr<IO> input)
{
	ChildPhaseCounts.fill(0);

	for (std::shared_ptr<InputBinding>& binding : Bindings)
	{
		binding->Process(event, input);
		ChildPhaseCounts[static_cast<uint8_t>(binding->GetPhase())]++;
	}

	switch (GetPhase())
	{
		case InputBindingPhase::Waiting:
			if (ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)] == Bindings.size())
			{
				SetPhase(InputBindingPhase::Active);
			}
			else if (
				ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Started)]
					+ ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)]
				> 0)
			{
				SetPhase(InputBindingPhase::Started);
			}
			break;
		case InputBindingPhase::Started:
			if (ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)] == Bindings.size())
			{
				SetPhase(InputBindingPhase::Active);
			}
			else if (
				ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Started)]
					+ ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)]
				== 0)
			{
				SetPhase(InputBindingPhase::Cancelled);
				SetPhase(InputBindingPhase::Waiting);
			}
			break;
		case InputBindingPhase::Active:
			if (ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)] != Bindings.size())
			{
				SetPhase(InputBindingPhase::Completed);

				if (ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Started)]
						+ ChildPhaseCounts[static_cast<uint8_t>(InputBindingPhase::Active)]
					> 0)
				{
					SetPhase(InputBindingPhase::Started);
				}
				else
				{
					SetPhase(InputBindingPhase::Waiting);
				}
			}
			break;
		case InputBindingPhase::Completed:
		case InputBindingPhase::Cancelled:
		case InputBindingPhase::LastEnum:
			// Should never happen
			break;
	}
}
