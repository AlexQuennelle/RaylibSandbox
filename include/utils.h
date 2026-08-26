#pragma once

#include <iostream>
#include <raylib.h>
#include <string>

static constexpr Color ERROR{.r = 220, .g = 0, .b = 0, .a = 0};
static constexpr Color SUCCESS{.r = 0, .g = 220, .b = 0, .a = 0};
static constexpr Color INFO{.r = 200, .g = 200, .b = 100, .a = 0};

/** @brief Resets all terminal styles and colours. */
inline void ClearStyles() { std::cout << "\033[0m"; }

/**
 * @brief Sets the foreground colour of the output terminal to the provided
 *        colour using ANSI escape codes.
 *
 * @param col Raylib colour to set text to.
 */
inline void SetTextColor(Color col)
{
	std::cout
		<< "\033[38;2;"
		<< std::to_string(col.r)
		<< ';'
		<< std::to_string(col.g)
		<< ';'
		<< std::to_string(col.b)
		<< 'm';
}
