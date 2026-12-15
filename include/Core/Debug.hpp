#pragma once

#include <csignal>
#include <iostream>
#include <print>
#include <string_view>

#include "Core/Program.hpp"

inline void __Assert(bool bCondition, std::string_view message = "", bool bBreak = true, bool bQuit = true)
{
	if (bCondition) return;

	std::println(std::cerr, "{}:{} ({}): {}", __FILE__, __LINE__, __func__, message);

	if (bBreak) std::raise(SIGTRAP);
	if (bQuit) QuitImmediate(1, message);
}

#ifndef NDEBUG
	#define ASSERT(...)            \
		do                         \
		{                          \
			__Assert(__VA_ARGS__); \
		}                          \
		while (false)
#else
	#define ASSERT(...) \
		do              \
		{               \
		}               \
		while (false)
#endif
