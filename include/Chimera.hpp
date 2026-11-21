#pragma once

#include <format>
#include <string_view>

constexpr std::string_view CHIMERA_VERSION = "0.1.0";

constexpr std::string GetHelp(std::string_view programName)
{
	return std::format(
		"Usage: {} [-c|--config <path>] [-d|--device <device_name>...]"
		R"(

If command line arguments are specified, they override config file values.

Options:
	-c, --config <path>           Path to config file. Default location is ~/.config/chimera/config.ini.
	-d, --device <device_name>    Name of device to grab input from. Specify multiple times for multiple devices.
	-v, --version                 Print version and exit.
	-h, --help                    Print help and exit.)",
		programName);
}
