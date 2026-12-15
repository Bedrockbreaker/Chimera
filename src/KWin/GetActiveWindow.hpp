#pragma once

#include <string_view>

constexpr std::string_view GET_ACTIVE_WINDOW = R"(
const cursorPos = workspace.cursorPos;
const window = workspace.activeWindow ?? {
	internalId: "{00000000-0000-0000-0000-000000000000}",
	x: -1,
	y: -1,
	width: -1,
	height: -1,
	resourceClass: ""
};

Reply(cursorPos.x, cursorPos.y, window.internalId.toString(), window.x, window.y, window.width, window.height, window.resourceClass);
)";
