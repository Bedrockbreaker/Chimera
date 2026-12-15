#pragma once

#include <cstdint>
#include <string>

namespace KWin
{
	///
	/// - `int32_t` cursorX
	/// - `int32_t` cursorY
	/// - `std::string` windowId
	/// - `int32_t` windowX
	/// - `int32_t` windowY
	/// - `int32_t` windowWidth
	/// - `int32_t` windowHeight
	/// - `std::string` resourceClass
	///
	using GetWindowT = void(int32_t, int32_t, std::string, int32_t, int32_t, int32_t, int32_t, std::string);
} //namespace KWin
