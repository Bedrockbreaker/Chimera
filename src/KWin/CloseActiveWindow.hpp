#pragma once

#include <string_view>

constexpr std::string_view CLOSE_ACTIVE_WINDOW = R"(
const window = workspace.activeWindow;
if (window) window.closeWindow();
)";
