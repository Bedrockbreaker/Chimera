#pragma once

#include <cstdint>

/// The phase of an input action
enum class InputActionPhase : uint8_t
{
	/// The input action is disabled
	Disabled,

	///
	/// The input action is enabled and waiting for input on its associated inputs.
	///
	/// This is the phase an input action goes gack to once it is Active, Completed, or Cancelled.
	///
	Waiting,

	///
	/// The inputs associated with the input action have changed such that it may lead to the input action becoming
	/// Active. This phase will only occur if there are additional requirements that must be met before the input action
	/// can become Active. Otherwise, the input action will immediately become Active.
	///
	Started,

	/// The input action has become active.
	Active,

	/// The input action has completed, whether it successfully became active or not.
	Ended
};
