#pragma once

#include <string_view>

constexpr std::string_view ACTIVATE_AND_GET_HOVERED_WINDOW = R"(
function GetMainWindowAt(point) {
	// result is already sorted, from top to bottom of window stack.
	const windows = workspace.windowAt(point, -1);

	for (let i = 0; i < windows.length; i++) {
		const window = windows[i];
		if (window.normalWindow && window.resourceClass !== "") return window;
	}

	return undefined;
}

const cursorPos = workspace.cursorPos;
const window = GetMainWindowAt(cursorPos);

if (window) {
	workspace.activeWindow = window;
} else {
	window = {
		internalId: "{00000000-0000-0000-0000-000000000000}",
		x: -1,
		y: -1,
		width: -1,
		height: -1,
		resourceClass: ""
	};
}

Reply(cursorPos.x, cursorPos.y, window.internalId.toString(), window.x, window.y, window.width, window.height, window.resourceClass);
)";
